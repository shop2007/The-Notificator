/*
 NOTA SVILUPPATORE Quando tutto è concluso, il wifi è configurato, ed attende aggiornamento OTA, 
 se invio stringa "CleanAll" cancella tutta la EEPROM e riparte
 ESP32-C3: configurazione Wi-Fi da seriale e aggiornamento OTA da browser.
 Al reset prova le credenziali Wi-Fi salvate e avvia la scansione se la
 connessione non riesce. 
 Il comando 16 riavvia la scelta della rete.
 Con Wi-Fi connesso e OTA pronta, il comando seriale CleanAll cancella la EEPROM e riavvia.
 Monitor Seriale: 115200 baud, terminatore "Nuova riga" oppure "Entrambi NL e CR".
 OTA: http://<IP mostrato sulla seriale>/, utente admin, password PIN5N in EEPROM
 (11111 solo se la configurazione EEPROM non e' valida). Caricare il file applicazione .ino.bin.
 Usare il partitions.csv originale e USB CDC On Boot = Enabled.
 La disposizione EEPROM e' compatibile con il firmware Camper Alarm.
*/
#include <EEPROM.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Update.h>

const uint32_t EEPROM_MAGIC = 0x43414D50UL;
const size_t EEPROM_SIZE = 320;
const size_t BLE_NAME_MAX_LEN = 25;
const char *DEFAULT_PIN5N = "11111";
const char *OTA_USER = "admin";
const unsigned long WIFI_CONNECT_TIMEOUT_MS = 15000UL;
const unsigned long WIFI_RETRY_MS = 15000UL;

// Non cambiare ordine, tipi o dimensioni: anche i campi non usati da questo
// sketch devono restare compatibili con il firmware caricato successivamente.
struct PersistedConfig {
  uint32_t magic;
  char pin5n[6];
  uint8_t pinCrc8;
  char ssid[51];
  char password[51];
  char phone[21];
  char apiKey[11];
  uint16_t delayExitSec;
  uint16_t delayEntrySec;
  uint16_t timeAlarmSec;
  uint8_t configCrc8;
};
struct BluetoothNameRecord {
  char name[BLE_NAME_MAX_LEN];
  uint8_t crc8;
};
const size_t BLUETOOTH_NAME_EEPROM_ADDRESS = sizeof(PersistedConfig);
struct WhatsAppEnabledRecord {
  uint8_t enabled;
  uint8_t crc8;
};
const size_t WHATSAPP_ENABLED_EEPROM_ADDRESS = BLUETOOTH_NAME_EEPROM_ADDRESS + sizeof(BluetoothNameRecord);
struct WhatsAppSecondRecipientRecord {
  char phone[21];
  char apiKey[11];
  uint8_t crc8;
};
const size_t WHATSAPP_SECOND_RECIPIENT_EEPROM_ADDRESS = WHATSAPP_ENABLED_EEPROM_ADDRESS + sizeof(WhatsAppEnabledRecord);
struct AlarmInsertionRecord {
  uint16_t count;
  uint8_t crc8;
};
const size_t ALARM_INSERTION_EEPROM_ADDRESS = WHATSAPP_SECOND_RECIPIENT_EEPROM_ADDRESS + sizeof(WhatsAppSecondRecipientRecord);
struct DebugMessagesRecord {
  uint8_t enabled;
  uint8_t crc8;
};
const size_t DEBUG_MESSAGES_EEPROM_ADDRESS = ALARM_INSERTION_EEPROM_ADDRESS + sizeof(AlarmInsertionRecord);
struct AutoArmRecord {
  uint8_t enabled;
  uint8_t crc8;
};
const size_t AUTO_ARM_EEPROM_ADDRESS = DEBUG_MESSAGES_EEPROM_ADDRESS + sizeof(DebugMessagesRecord);
struct PirAlarmInputRecord {
  uint8_t activeLevel;
  uint8_t crc8;
};
const size_t PIR_ALARM_INPUT_EEPROM_ADDRESS = AUTO_ARM_EEPROM_ADDRESS + sizeof(AutoArmRecord);
struct RelayOutputInvertedRecord {
  uint8_t inverted;
  uint8_t crc8;
};
const size_t RELAY_OUTPUT_INVERTED_EEPROM_ADDRESS = PIR_ALARM_INPUT_EEPROM_ADDRESS + sizeof(PirAlarmInputRecord);
struct TelegramConfigRecord {
  char botToken[65];
  char chatId[22];
  uint8_t crc8;
};
const size_t TELEGRAM_CONFIG_EEPROM_ADDRESS =
    RELAY_OUTPUT_INVERTED_EEPROM_ADDRESS + sizeof(RelayOutputInvertedRecord);
static_assert(sizeof(PersistedConfig) == 156 && offsetof(PersistedConfig, configCrc8) == 152,
              "Formato EEPROM principale modificato");
static_assert(TELEGRAM_CONFIG_EEPROM_ADDRESS == 229 &&
              TELEGRAM_CONFIG_EEPROM_ADDRESS + sizeof(TelegramConfigRecord) <= EEPROM_SIZE,
              "Indirizzi EEPROM modificati");

PersistedConfig config;
bool configurationValid = false;
WebServer otaServer(80);
bool otaServerStarted = false;
bool otaUploadAuthorized = false;
bool otaUploadStarted = false;
bool otaUploadCompleted = false;
unsigned long lastWifiTry = 0;
enum WifiWizardState : uint8_t { WIFI_WIZARD_IDLE, WIFI_WIZARD_WAIT_NETWORK, WIFI_WIZARD_WAIT_PASSWORD };
WifiWizardState wifiWizardState = WIFI_WIZARD_IDLE;
int wifiWizardNetworkCount = 0;
String wifiWizardSelectedSsid;

uint8_t crc8(const uint8_t *data, size_t length) {
  uint8_t crc = 0;
  while (length--) {
    crc ^= *data++;
    for (uint8_t bit = 0; bit < 8; bit++)
      crc = (crc & 0x80) ? (uint8_t)((crc << 1) ^ 0x07) : (uint8_t)(crc << 1);
  }
  return crc;
}

uint8_t configCrc(const PersistedConfig &value) {
  return crc8((const uint8_t *)&value, offsetof(PersistedConfig, configCrc8));
}

void copyText(char *target, size_t targetSize, const String &value) {
  strncpy(target, value.c_str(), targetSize - 1);
  target[targetSize - 1] = '\0';
}

bool configCrcValid(const PersistedConfig &value) {
  if (value.magic != EEPROM_MAGIC ||
      memchr(value.pin5n, '\0', sizeof(value.pin5n)) == NULL ||
      strlen(value.pin5n) != 5 ||
      memchr(value.ssid, '\0', sizeof(value.ssid)) == NULL ||
      memchr(value.password, '\0', sizeof(value.password)) == NULL ||
      value.configCrc8 != configCrc(value) ||
      value.pinCrc8 != crc8((const uint8_t *)value.pin5n, 5))
    return false;
  for (size_t i = 0; i < 5; i++)
    if (value.pin5n[i] < '0' || value.pin5n[i] > '9') return false;
  return true;
}

bool loadConfig() {
  EEPROM.get(0, config);
  return configCrcValid(config);
}

bool saveConfig() {
  config.magic = EEPROM_MAGIC;
  config.pinCrc8 = crc8((const uint8_t *)config.pin5n, 5);
  config.configCrc8 = configCrc(config);
  EEPROM.put(0, config);
  if (!EEPROM.commit()) {
    configurationValid = false;
    return false;
  }
  configurationValid = true;
  return true;
}

bool saveWiFiConfig(const String &ssid, const String &password) {
  PersistedConfig updated;
  memcpy(&updated, &config, sizeof(updated)); // Conserva anche il padding incluso nel CRC.
  updated.magic = EEPROM_MAGIC;
  copyText(updated.ssid, sizeof(updated.ssid), ssid);
  copyText(updated.password, sizeof(updated.password), password);
  updated.pinCrc8 = crc8((const uint8_t *)updated.pin5n, 5);
  updated.configCrc8 = configCrc(updated);
  EEPROM.put(0, updated); // I record successivi al principale restano invariati.
  if (!EEPROM.commit()) {
    EEPROM.put(0, config);
    Serial.println("EEPROM: salvataggio fallito; riprovare la password.");
    return false;
  }
  memcpy(&config, &updated, sizeof(config));
  configurationValid = true;
  return true;
}

bool clearAllEeprom() {
  uint8_t previous[EEPROM_SIZE];
  for (size_t address = 0; address < EEPROM_SIZE; address++)
    previous[address] = EEPROM.read(address);
  for (size_t address = 0; address < EEPROM_SIZE; address++)
    EEPROM.write(address, 0xFF);
  if (EEPROM.commit()) return true;

  for (size_t address = 0; address < EEPROM_SIZE; address++)
    EEPROM.write(address, previous[address]);
  if (EEPROM.commit())
    Serial.println("Errore: cancellazione EEPROM fallita; dati ripristinati.");
  else
    Serial.println("Errore: cancellazione e ripristino EEPROM falliti.");
  return false;
}

void stopOtaServer() {
  if (otaServerStarted) otaServer.stop();
  otaServerStarted = false;
}

bool connectWiFi(const String &ssid, const String &password) {
  stopOtaServer();
  WiFi.disconnect(false);
  lastWifiTry = millis();
  Serial.println("WiFi: connessione a " + ssid);
  WiFi.begin(ssid.c_str(), password.c_str());
  while (WiFi.status() != WL_CONNECTED && millis() - lastWifiTry < WIFI_CONNECT_TIMEOUT_MS) delay(20);
  if (WiFi.status() == WL_CONNECTED) return true;
  WiFi.disconnect(false);
  Serial.println("WiFi: connessione non riuscita.");
  return false;
}

void finishWifiWizard() {
  WiFi.scanDelete();
  wifiWizardNetworkCount = 0;
  wifiWizardSelectedSsid = "";
  wifiWizardState = WIFI_WIZARD_IDLE;
  lastWifiTry = millis() - WIFI_RETRY_MS;
  Serial.println("Cerca e configura rete WiFi");
}

void startWifiWizard() {
  stopOtaServer();
  WiFi.disconnect(false);
  WiFi.scanDelete();
  Serial.println("Cerca e configura rete WiFi: scansione in corso...");
  int found = WiFi.scanNetworks(false, true);
  if (found <= 0) {
    Serial.println(found == 0 ? "WiFi: nessuna rete trovata." : "WiFi: scansione fallita.");
    finishWifiWizard();
    return;
  }
  wifiWizardNetworkCount = found;
  wifiWizardState = WIFI_WIZARD_WAIT_NETWORK;
  for (int i = 0; i < found; i++) {
    String ssid = WiFi.SSID(i);
    if (!ssid.length()) ssid = "<rete nascosta>";
    Serial.println(String(i + 1) + ") " + ssid + "  " + String(WiFi.RSSI(i)) + " dBm  " +
                   (WiFi.encryptionType(i) == WIFI_AUTH_OPEN ? "aperta" : "protetta"));
  }
  Serial.println(configurationValid && config.ssid[0]
                 ? "Invia il numero della rete; 0 annulla e usa il WiFi gia' salvato."
                 : "Invia il numero della rete; 0 annulla.");
}

void processWifiWizardInput(const String &raw) {
  // Non togliere gli spazi dalla password: possono farne parte.
  String value = raw;
  if (wifiWizardState != WIFI_WIZARD_WAIT_PASSWORD) value.trim();
  if (!value.length()) return;
  if (value == "0") {
    Serial.println("WiFi: configurazione annullata.");
    finishWifiWizard();
    return;
  }
  if (wifiWizardState == WIFI_WIZARD_WAIT_NETWORK) {
    for (size_t i = 0; i < value.length(); i++) {
      if (value[i] < '0' || value[i] > '9') {
        Serial.println("Invia un numero di rete valido.");
        return;
      }
    }
    long selected = value.toInt();
    if (selected < 1 || selected > wifiWizardNetworkCount) {
      Serial.println("Numero fuori elenco.");
      return;
    }
    wifiWizardSelectedSsid = WiFi.SSID(selected - 1);
    if (!wifiWizardSelectedSsid.length()) {
      Serial.println("Rete nascosta non configurabile da questo menu.");
      return;
    }
    wifiWizardState = WIFI_WIZARD_WAIT_PASSWORD;
    Serial.println("WiFi scelta: " + wifiWizardSelectedSsid);
    Serial.println("Invia la password (massimo 50 caratteri), - per rete aperta, 0 per annullare.");
    return;
  }
  if (wifiWizardState != WIFI_WIZARD_WAIT_PASSWORD) return;
  String password = value == "-" ? "" : value;
  if (password.length() >= sizeof(config.password)) {
    Serial.println("Password troppo lunga: massimo 50 caratteri.");
    return;
  }
  if (!connectWiFi(wifiWizardSelectedSsid, password)) {
    Serial.println("Invia nuovamente la password, oppure 0 per annullare.");
    return;
  }
  if (!saveWiFiConfig(wifiWizardSelectedSsid, password)) {
    WiFi.disconnect(false);
    return;
  }
  Serial.println("WiFi connesso: SSID e PASSWORD salvati in EEPROM.");
  finishWifiWizard();
}

bool otaAuthorized() {
  return otaServer.authenticate(OTA_USER, config.pin5n);
}

void setupOta() {
  otaServer.on("/", HTTP_GET, []() {
    if (!otaAuthorized()) { otaServer.requestAuthentication(); return; }
    otaServer.send(200, "text/html; charset=utf-8",
      "<!doctype html><html lang='it'><meta name='viewport' content='width=device-width,initial-scale=1'>"
      "<title>ESP32-C3 OTA</title><h2>Aggiornamento OTA</h2>"
      "<p>Seleziona il file applicazione .ino.bin.</p>"
      "<form method='POST' action='/update' enctype='multipart/form-data'>"
      "<input type='file' name='firmware' accept='.bin' required>"
      "<input type='submit' value='Aggiorna-Update'></form></html>");
  });
  otaServer.on("/update", HTTP_POST, []() {
    bool authorized = otaAuthorized();
    bool completed = authorized && otaUploadAuthorized && otaUploadCompleted;
    if (Update.isRunning()) Update.abort();
    otaUploadAuthorized = otaUploadStarted = otaUploadCompleted = false;
    if (!authorized) { otaServer.requestAuthentication(); return; }
    otaServer.sendHeader("Connection", "close");
    otaServer.send(completed ? 200 : 400, "text/plain; charset=utf-8",
                   completed ? "OTA completata, riavvio" : "OTA fallita o file mancante");
    if (completed) { delay(500); ESP.restart(); }
  }, []() {
    HTTPUpload &upload = otaServer.upload();
    if (upload.status == UPLOAD_FILE_START) {
      if (Update.isRunning()) Update.abort();
      otaUploadAuthorized = otaAuthorized();
      otaUploadStarted = otaUploadCompleted = false;
      if (otaUploadAuthorized) {
        otaUploadStarted = Update.begin(UPDATE_SIZE_UNKNOWN);
        if (!otaUploadStarted) Update.printError(Serial);
      }
    } else if (upload.status == UPLOAD_FILE_WRITE && otaUploadStarted) {
      if (Update.write(upload.buf, upload.currentSize) != upload.currentSize) {
        Update.printError(Serial);
        Update.abort();
        otaUploadStarted = false;
      }
    } else if (upload.status == UPLOAD_FILE_END && otaUploadStarted) {
      otaUploadCompleted = upload.totalSize > 0 && Update.end(true);
      if (!otaUploadCompleted) {
        Update.printError(Serial);
        Update.abort();
      }
      otaUploadStarted = false;
    } else if (upload.status == UPLOAD_FILE_ABORTED) {
      if (Update.isRunning()) Update.abort();
      otaUploadAuthorized = otaUploadStarted = otaUploadCompleted = false;
      Serial.println("OTA: caricamento interrotto.");
    }
  });
}

void serviceOta() {
  if (WiFi.status() != WL_CONNECTED) {
    stopOtaServer();
    if (wifiWizardState == WIFI_WIZARD_IDLE && configurationValid && config.ssid[0] &&
        millis() - lastWifiTry >= WIFI_RETRY_MS) {
      lastWifiTry = millis();
      Serial.println("WiFi: riconnessione alla rete salvata " + String(config.ssid));
      WiFi.disconnect(false);
      WiFi.begin(config.ssid, config.password);
    }
    return;
  }
  if (!otaServerStarted) {
    otaServer.begin();
    otaServerStarted = true;
    Serial.println("Apri su Browser CROME: http://" + WiFi.localIP().toString() + "/");
    Serial.println("Credenziali aggiornamento: admin; password: " + String(config.pin5n) + ".");
  }
  otaServer.handleClient();
}

void serviceSerial() {
  static String line;
  static bool overflow = false;
  while (Serial.available()) {
    char c = (char)Serial.read();
    if (c == '\r') continue;
    if (c != '\n') {
      if (line.length() < 100) line += c;
      else overflow = true;
      continue;
    }
    if (overflow) Serial.println("Input troppo lungo: riga ignorata.");
    else if (wifiWizardState != WIFI_WIZARD_IDLE) processWifiWizardInput(line);
    else {
      line.trim();
      if (line == "CleanAll") {
        if (configurationValid && WiFi.status() == WL_CONNECTED && otaServerStarted) {
          Serial.println("CleanAll: cancellazione EEPROM in corso...");
          if (clearAllEeprom()) {
            Serial.println("EEPROM cancellata. Riavvio...");
            Serial.flush();
            delay(500);
            ESP.restart();
          }
        } else {
          Serial.println("CleanAll disponibile solo con WiFi connesso e OTA pronta.");
        }
      } else if (line == "16") startWifiWizard();
      else if (line.length()) Serial.println("Cerca e configura rete WiFi");
    }
    line = "";
    overflow = false;
  }
}

void setup() {
  Serial.begin(115200);
  delay(1500); // Tempo per aprire la seriale USB dopo il reset.
  String sketchPath = __FILE__;
  int pathSeparator = max(sketchPath.lastIndexOf('/'), sketchPath.lastIndexOf('\\'));
  String sketchFileName = sketchPath.substring(pathSeparator + 1);
  if (sketchFileName.endsWith(".ino.cpp")) sketchFileName.remove(sketchFileName.length() - 4);
  Serial.println(sketchFileName + " - WiFi e OTA");
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(false);
  WiFi.setSleep(false);
  Serial.println("MAC address ESP32-C3 (WiFi STA): " + WiFi.macAddress());
  if (!EEPROM.begin(EEPROM_SIZE)) {
    Serial.println("Errore: impossibile inizializzare la EEPROM. Riavviare.");
    while (true) delay(1000);
  }
  configurationValid = loadConfig();
  if (!configurationValid) {
    memset(&config, 0, sizeof(config));
    copyText(config.pin5n, sizeof(config.pin5n), DEFAULT_PIN5N);
    if (!saveConfig()) {
      Serial.println("Errore: inizializzazione configurazione EEPROM fallita. Riavviare.");
      while (true) delay(1000);
    }
    Serial.println("Configurazione EEPROM non valida: inizializzato il record principale.");
  } else {
    Serial.println("Configurazione EEPROM valida.");
  }
  setupOta();
  if (config.ssid[0]) {
    if (connectWiFi(config.ssid, config.password)) {
      Serial.println("WiFi connesso: credenziali salvate in EEPROM.");
    } else {
      startWifiWizard();
    }
  } else {
    startWifiWizard();
  }
}

void loop() {
  serviceSerial();
  serviceOta();
  delay(5);
}

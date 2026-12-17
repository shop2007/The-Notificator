#include <Arduino.h>
#include <ArduinoOTA.h>
#include <EEPROM.h>
#include <WiFi.h>
#include <stddef.h>

constexpr char OTA_PASSWORD[] = "";
constexpr uint32_t EEPROM_MAGIC = 0x43414D50UL;
constexpr size_t EEPROM_SIZE = 256;

// Ingressi digitali.
constexpr uint8_t SCK_AD0_D5_PIN1 = 5;  // INPUT-PIR Pulldown esterno sulla scheda
constexpr uint8_t MOSI_D6_PIN2 = 6;  // OTA Jumper JP1 verso massa -pullup interno
constexpr uint8_t SS_D7_PIN3 = 7;   // AUX Jumper JP2 verso massa -pullup interno
constexpr uint8_t RX_D20_PIN7 = 20; // AUX2 Jumper JP3 verso massa -pullup interno
constexpr uint8_t MISO_AD2_D2_PIN11 = 2; // Pulldown esterno sulla scheda
constexpr uint8_t AD3_PWM_D3_PIN12 = 3;
constexpr uint8_t SCK_AD4_D4_PIN13 = 4;

// Ingressi analogici: trimmer RV1 e partitore R5/R6.
constexpr uint8_t AD0_PWM_D0_PIN9 = 0; // trimmer RV1
constexpr uint8_t AD1_PWM_D1_PIN10 = 1; // partitore R5/R6

// Uscite: i LED D4/D5 sono collegati al +3,3 V e si accendono a LOW.
constexpr uint8_t LED_SDA_D8_PIN4 = 8; // BUILTIN LED
constexpr uint8_t BOOT_SCL_D9_PIN5 = 9; // OUTPUT NON CONNESSO
constexpr uint8_t RELAY_PWM_D10_PIN6 = 10; // RELAY PIN
constexpr uint8_t LEDAUX_TXD_D21_PIN8 = 21; //LED AUX

constexpr uint32_t REPORT_INTERVAL_MS = 1000;
constexpr uint32_t WIFI_RETRY_INTERVAL_MS = 15000;
constexpr uint8_t OUTPUT_COUNT = 4;

struct PersistedWifiConfig {
  uint32_t magic;
  char ssid[51];
  char password[51];
  uint8_t crc8;
};

enum class WifiSetupState : uint8_t {
  IDLE,
  CHOOSE_NETWORK,
  ENTER_HIDDEN_SSID,
  ENTER_PASSWORD
};

struct TestOutput {
  const char *name;
  uint8_t pin;
  uint8_t activeLevel;
};

const TestOutput testOutputs[OUTPUT_COUNT] = {
    {"LED builtin LED_SDA_D8_PIN4", LED_SDA_D8_PIN4, LOW},
    {"BOOT_SCL_D9_PIN5", BOOT_SCL_D9_PIN5, LOW},
    {"RELAY_PWM_D10_PIN6", RELAY_PWM_D10_PIN6, HIGH},
    {"LEDAUX_TXD_D21_PIN8", LEDAUX_TXD_D21_PIN8, LOW},
};

const uint8_t digitalInputPins[] = {
    SCK_AD0_D5_PIN1, MOSI_D6_PIN2, SS_D7_PIN3, RX_D20_PIN7,
    MISO_AD2_D2_PIN11, AD3_PWM_D3_PIN12, SCK_AD4_D4_PIN13};
const char *const digitalInputNames[] = {
    "PIR SCK_AD0_D5_PIN1", "OTA MOSI_D6_PIN2", "JP2 SS_D7_PIN3", "JP3 RX_D20_PIN7",
    "MISO_AD2_D2_PIN11", "AD3_PWM_D3_PIN12", "SCK_AD4_D4_PIN13"};
constexpr size_t DIGITAL_INPUT_COUNT =
    sizeof(digitalInputPins) / sizeof(digitalInputPins[0]);

uint32_t lastReportMs = 0;
uint32_t lastWifiAttemptMs = 0;
uint8_t activeOutputIndex = OUTPUT_COUNT - 1;
bool otaRequested = false;
bool otaServerStarted = false;
bool otaInProgress = false;
bool eepromReady = false;
bool wifiConfigLoaded = false;
bool otaConfigWarningPrinted = false;
WifiSetupState wifiSetupState = WifiSetupState::IDLE;
PersistedWifiConfig wifiConfig = {};
String pendingWifiSsid;
String serialLine;
bool serialLineOverflow = false;

uint8_t crc8(const uint8_t *data, size_t length) {
  uint8_t crc = 0;
  while (length--) {
    crc ^= *data++;
    for (uint8_t bit = 0; bit < 8; ++bit) {
      crc = (crc & 0x80) ? static_cast<uint8_t>((crc << 1) ^ 0x07)
                         : static_cast<uint8_t>(crc << 1);
    }
  }
  return crc;
}

bool loadWifiConfig() {
  EEPROM.get(0, wifiConfig);
  return wifiConfig.magic == EEPROM_MAGIC &&
         wifiConfig.crc8 == crc8(reinterpret_cast<const uint8_t *>(&wifiConfig),
                                offsetof(PersistedWifiConfig, crc8)) &&
         memchr(wifiConfig.ssid, '\0', sizeof(wifiConfig.ssid)) != nullptr &&
         wifiConfig.ssid[0] != '\0' &&
         memchr(wifiConfig.password, '\0', sizeof(wifiConfig.password)) != nullptr;
}

bool saveWifiConfig(const String &ssid, const String &password) {
  if (!eepromReady || ssid.isEmpty() || ssid.length() >= sizeof(wifiConfig.ssid) ||
      password.length() >= sizeof(wifiConfig.password)) {
    return false;
  }

  PersistedWifiConfig previousConfig = wifiConfig;
  PersistedWifiConfig newConfig = {};
  newConfig.magic = EEPROM_MAGIC;
  ssid.toCharArray(newConfig.ssid, sizeof(newConfig.ssid));
  password.toCharArray(newConfig.password, sizeof(newConfig.password));
  newConfig.crc8 = crc8(reinterpret_cast<const uint8_t *>(&newConfig),
                        offsetof(PersistedWifiConfig, crc8));
  EEPROM.put(0, newConfig);
  if (!EEPROM.commit()) {
    EEPROM.put(0, previousConfig);
    Serial.println(F("Errore: salvataggio credenziali Wi-Fi in EEPROM non riuscito."));
    return false;
  }

  wifiConfig = newConfig;
  wifiConfigLoaded = true;
  Serial.print(F("Credenziali Wi-Fi salvate per la rete: "));
  Serial.println(wifiConfig.ssid);
  if (otaRequested) {
    Serial.println(F("JP1/GPIO6 e' a massa: avvio connessione OTA."));
  } else {
    Serial.println(F("Per usare OTA, riavvia con JP1/GPIO6 a massa."));
  }
  return true;
}

void setAllOutputsOff() {
  for (uint8_t i = 0; i < OUTPUT_COUNT; ++i) {
    digitalWrite(testOutputs[i].pin, !testOutputs[i].activeLevel);
  }
}

void printReadings() {
  Serial.println(F("\n--- Ingressi digitali ---"));
  for (size_t i = 0; i < DIGITAL_INPUT_COUNT; ++i) {
    Serial.print(digitalInputNames[i]);
    Serial.print(F(": "));
    Serial.println(digitalRead(digitalInputPins[i]));
  }

  Serial.println(F("--- Ingressi analogici (ADC raw, 12 bit) ---"));
  Serial.print(F("Trimmer RV1 GPIO0: "));
  Serial.println(analogRead(AD0_PWM_D0_PIN9));
  Serial.print(F("Partitore R5/R6 GPIO1: "));
  Serial.println(analogRead(AD1_PWM_D1_PIN10));
}

void beginWifiSetup() {
  if (!eepromReady) {
    Serial.println(F("Errore: EEPROM non disponibile, impossibile salvare le credenziali."));
    return;
  }
  if (otaServerStarted || (otaRequested && wifiConfigLoaded)) {
    Serial.println(F("Per cambiare rete, riavvia con JP1/GPIO6 aperto e invia W."));
    return;
  }

  setAllOutputsOff();
  wifiSetupState = WifiSetupState::CHOOSE_NETWORK;
  Serial.println(F("Scansione reti Wi-Fi..."));
  WiFi.mode(WIFI_STA);
  const int networkCount = WiFi.scanNetworks();
  if (networkCount < 0) {
    Serial.printf("Scansione Wi-Fi non riuscita (errore %d).\n", networkCount);
    wifiSetupState = WifiSetupState::IDLE;
    WiFi.scanDelete();
    WiFi.mode(WIFI_OFF);
    return;
  }

  Serial.println(F("Reti trovate:"));
  for (int i = 0; i < networkCount; ++i) {
    Serial.printf("%d) %s  RSSI %d dBm  %s\n", i + 1,
                  WiFi.SSID(i).c_str(), WiFi.RSSI(i),
                  WiFi.encryptionType(i) == WIFI_AUTH_OPEN ? "aperta" : "protetta");
  }
  Serial.println(F("0) Inserisci manualmente un SSID nascosto"));
  Serial.println(F("Invia il numero della rete da usare; Q annulla."));
}

void handleWifiSetupLine(String line) {
  line.trim();
  if (line.equalsIgnoreCase("q")) {
    wifiSetupState = WifiSetupState::IDLE;
    pendingWifiSsid = "";
    WiFi.scanDelete();
    WiFi.mode(WIFI_OFF);
    Serial.println(F("Configurazione Wi-Fi annullata."));
    return;
  }

  if (wifiSetupState == WifiSetupState::IDLE) {
    if (line.equalsIgnoreCase("w")) {
      beginWifiSetup();
    } else if (line.equalsIgnoreCase("?")) {
      Serial.println(F("Invia W per cercare e configurare una rete Wi-Fi."));
    }
    return;
  }

  if (wifiSetupState == WifiSetupState::CHOOSE_NETWORK) {
    bool numeric = line.length() > 0;
    for (size_t i = 0; i < line.length(); ++i) {
      if (!isDigit(line[i])) {
        numeric = false;
        break;
      }
    }
    if (!numeric) {
      Serial.println(F("Scelta non valida: invia il numero mostrato oppure Q."));
      return;
    }

    const long choice = line.toInt();
    if (choice == 0) {
      wifiSetupState = WifiSetupState::ENTER_HIDDEN_SSID;
      Serial.println(F("Inserisci SSID (massimo 50 caratteri):"));
      return;
    }

    const int networkCount = WiFi.scanComplete();
    if (choice < 1 || choice > networkCount) {
      Serial.println(F("Numero rete non valido; riprova oppure invia Q."));
      return;
    }

    const int selectedNetwork = static_cast<int>(choice - 1);
    pendingWifiSsid = WiFi.SSID(selectedNetwork);
    const bool openNetwork =
        WiFi.encryptionType(selectedNetwork) == WIFI_AUTH_OPEN;
    WiFi.scanDelete();
    if (openNetwork) {
      Serial.println(F("Rete aperta: nessuna password richiesta."));
      saveWifiConfig(pendingWifiSsid, "");
      pendingWifiSsid = "";
      wifiSetupState = WifiSetupState::IDLE;
      WiFi.mode(otaRequested ? WIFI_STA : WIFI_OFF);
    } else {
      wifiSetupState = WifiSetupState::ENTER_PASSWORD;
      Serial.println(F("Inserisci la password Wi-Fi (massimo 50 caratteri):"));
    }
    return;
  }

  if (wifiSetupState == WifiSetupState::ENTER_HIDDEN_SSID) {
    if (line.isEmpty() || line.length() >= sizeof(wifiConfig.ssid)) {
      Serial.println(F("SSID non valido: deve contenere da 1 a 50 caratteri."));
      return;
    }
    pendingWifiSsid = line;
    wifiSetupState = WifiSetupState::ENTER_PASSWORD;
    Serial.println(F("Inserisci la password Wi-Fi (massimo 50 caratteri; vuota per rete aperta):"));
    return;
  }

  if (wifiSetupState == WifiSetupState::ENTER_PASSWORD) {
    if (line.length() >= sizeof(wifiConfig.password)) {
      Serial.println(F("Password troppo lunga: massimo 50 caratteri."));
      return;
    }
    saveWifiConfig(pendingWifiSsid, line);
    pendingWifiSsid = "";
    wifiSetupState = WifiSetupState::IDLE;
    WiFi.mode(otaRequested ? WIFI_STA : WIFI_OFF);
  }
}

void serviceSerialInput() {
  while (Serial.available()) {
    const char input = static_cast<char>(Serial.read());
    if (input == '\r' || input == '\n') {
      if (serialLineOverflow) {
        Serial.println(F("Riga troppo lunga; comando ignorato."));
      } else if (serialLine.length() > 0 ||
                 wifiSetupState == WifiSetupState::ENTER_PASSWORD) {
        handleWifiSetupLine(serialLine);
      }
      serialLine = "";
      serialLineOverflow = false;
    } else if (serialLine.length() < 80) {
      serialLine += input;
    } else {
      serialLineOverflow = true;
    }
  }
}

void serviceOta() {
  if (!otaRequested) {
    return;
  }

  if (!wifiConfigLoaded) {
    if (!otaConfigWarningPrinted) {
      Serial.println(F("OTA non disponibile: configura prima il Wi-Fi inviando W."));
      otaConfigWarningPrinted = true;
    }
    return;
  }

  if (otaServerStarted) {
    ArduinoOTA.handle();
    return;
  }
  if (otaInProgress) {
    return;
  }

  if (WiFi.status() != WL_CONNECTED) {
    if (lastWifiAttemptMs != 0 &&
        millis() - lastWifiAttemptMs < WIFI_RETRY_INTERVAL_MS) {
      return;
    }

    lastWifiAttemptMs = millis();
    Serial.println(F("OTA: connessione Wi-Fi in corso..."));
    WiFi.begin(wifiConfig.ssid, wifiConfig.password);
    return;
  }

  if (!otaServerStarted) {
    ArduinoOTA.setHostname("test-pcb-camper-03");
    if (OTA_PASSWORD[0] != '\0') {
      ArduinoOTA.setPassword(OTA_PASSWORD);
    } else {
      Serial.println(F("OTA: nessuna password impostata"));
    }
    ArduinoOTA.onStart([]() {
      otaInProgress = true;
      setAllOutputsOff();
      Serial.println(F("\nOTA: aggiornamento avviato, uscite disattivate"));
    });
    ArduinoOTA.onEnd([]() {
      Serial.println(F("\nOTA: aggiornamento completato, riavvio in corso"));
    });
    ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
      const unsigned int percent = total == 0 ? 0 : (progress * 100U) / total;
      Serial.printf("OTA: %u%%\r", percent);
    });
    ArduinoOTA.onError([](ota_error_t error) {
      otaInProgress = false;
      setAllOutputsOff();
      Serial.printf("\nOTA: errore %u\n", static_cast<unsigned int>(error));
    });
    ArduinoOTA.begin();
    otaServerStarted = true;
    Serial.print(F("OTA pronto; IP: "));
    Serial.println(WiFi.localIP());
  }
}

void setup() {
  Serial.begin(115200);
  eepromReady = EEPROM.begin(EEPROM_SIZE);
  if (eepromReady) {
    wifiConfigLoaded = loadWifiConfig();
  }
  analogReadResolution(12);

  pinMode(SCK_AD0_D5_PIN1, INPUT);
  pinMode(MISO_AD2_D2_PIN11, INPUT);
  pinMode(MOSI_D6_PIN2, INPUT_PULLUP); 
  pinMode(SS_D7_PIN3, INPUT_PULLUP);
  pinMode(RX_D20_PIN7, INPUT_PULLUP);
  pinMode(AD3_PWM_D3_PIN12, INPUT);
  pinMode(SCK_AD4_D4_PIN13, INPUT_PULLUP);
  pinMode(AD0_PWM_D0_PIN9, INPUT);
  pinMode(AD1_PWM_D1_PIN10, INPUT);

  for (uint8_t i = 0; i < OUTPUT_COUNT; ++i) {
    digitalWrite(testOutputs[i].pin, !testOutputs[i].activeLevel);
    pinMode(testOutputs[i].pin, OUTPUT);
  }
  setAllOutputsOff();

  Serial.println(F("Test PCB ESP32-C3 avviato - seriale 115200 baud"));
  Serial.println(F("Letture ingressi e ADC ogni secondo."));
  Serial.println(F("Attenzione: il rele GPIO10 viene azionato a turno."));
  if (!eepromReady) {
    Serial.println(F("Errore: EEPROM non disponibile."));
  } else if (wifiConfigLoaded) {
    Serial.print(F("Credenziali Wi-Fi caricate per: "));
    Serial.println(wifiConfig.ssid);
  } else {
    Serial.println(F("Wi-Fi non configurato: invia W dal monitor seriale."));
  }
  Serial.println(F("Invia W per scegliere una rete Wi-Fi, ? per l'aiuto."));

  otaRequested = digitalRead(MOSI_D6_PIN2) == LOW;
  if (otaRequested) {
    Serial.println(F("JP1/GPIO6 a massa: modalita' OTA richiesta"));
    if (wifiConfigLoaded) {
      WiFi.mode(WIFI_STA);
    }
  } else {
    Serial.println(F("JP1/GPIO6 aperto: OTA disattivato"));
  }
}

void loop() {
  serviceSerialInput();
  serviceOta();
  if (otaInProgress || wifiSetupState != WifiSetupState::IDLE) {
    return;
  }

  const uint32_t now = millis();
  if (now - lastReportMs < REPORT_INTERVAL_MS) {
    return;
  }
  lastReportMs = now;

  setAllOutputsOff();
  activeOutputIndex = (activeOutputIndex + 1) % OUTPUT_COUNT;
  digitalWrite(testOutputs[activeOutputIndex].pin,
               testOutputs[activeOutputIndex].activeLevel);

  Serial.println(F("\n=============================="));
  Serial.print(F("USCITA ATTIVA: "));
  Serial.println(testOutputs[activeOutputIndex].name);
  printReadings();
}

#include <WiFi.h>

const char* ssid     = "WINDTxxxxxxx";
const char* password = "4br6t9xxxxxx";

// Tempo massimo di attesa per la connessione (in millisecondi)
const unsigned long timeoutConnessione = 15000; 
unsigned long tempoInizio = 0;

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\nAvvio configurazione Wi-Fi...");
  
  // Imposta esplicitamente la modalità Station per evitare conflitti
  WiFi.mode(WIFI_STA);
  
  connettiWiFi();
}

void loop() {
  // Verifica se la connessione cade mentre il programma è in esecuzione
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("\n[Avviso] Connessione persa. Riprovo a connettere...");
    WiFi.disconnect(); // Pulisce lo stato precedente
    delay(1000);
    WiFi.begin(ssid, password);
    
    unsigned long startRetry = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - startRetry < 10000) {
      delay(500);
      Serial.print(".");
    }
    
    if (WiFi.status() == WL_CONNECTED) {
      Serial.println("\n[Successo] Riconnesso!");
      Serial.print("IP: ");
      Serial.println(WiFi.localIP());
    }
  }
  
  delay(5000); // Controlla lo stato ogni 5 secondi
}

void connettiWiFi() {
  WiFi.begin(ssid, password);
  tempoInizio = millis();

  Serial.print("Connessione a ");
  Serial.print(ssid);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");

    // Se supera il timeout, evita il blocco e riprova pulendo lo stack
    if (millis() - tempoInizio > timeoutConnessione) {
      Serial.println("\n[Errore] Timeout di connessione scaduto.");
      Serial.println("Verifica che la rete sia a 2.4 GHz (l'ESP32-C3 NON supporta i 5 GHz).");
      
      // Riavvia il modulo Wi-Fi
      WiFi.disconnect(true);
      delay(1000);
      WiFi.begin(ssid, password);
      tempoInizio = millis(); // Reset del timer
    }
  }

  Serial.println("\n[Successo] Connessione Wi-Fi stabilita!");
  Serial.print("Indirizzo IP: ");
  Serial.println(WiFi.localIP());
  Serial.print("RSSI: ");
  Serial.print(WiFi.RSSI());
  Serial.println(" dBm");
}
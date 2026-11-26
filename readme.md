**[English Version](#english-version)**

# Camper Alarm ESP32-C3
## La sicurezza intelligente per camper, van e veicoli ricreazionali

Proteggere il proprio camper significa poter contare su un sistema affidabile, configurabile e sempre pronto a segnalare situazioni anomale. **Camper Alarm ESP32-C3** nasce per offrire una soluzione compatta e versatile per il controllo dell’allarme, con gestione locale, Bluetooth, Wi-Fi e notifiche Telegram.

---

### Protezione contro le intrusioni
Il sistema controlla un ingresso PIR o un contatto di allarme preesistente, e rileva automaticamente l’apertura o l’attivazione del sensore.

È possibile configurare:
- Il livello di allarme attivo:
  - Allarme attivo con ingresso a `0` (0 volt)
  - Allarme attivo con ingresso a `1` (+12volt)
- Ritardo di uscita prima dell’inserimento effettivo
- Ritardo di ingresso prima dell’attivazione della sirena
- Durata dell’attivazione del relè sirena

Questa flessibilità permette di adattare il dispositivo a sensori normalmente aperti, normalmente chiusi e a diverse configurazioni elettriche dell’impianto.

---

### Relè configurabile
L’uscita relè può essere adattata al tipo di dispositivo collegato:
- Sirena
- Lampeggiante
- Blocco motore
- Segnalatore luminoso
- Dispositivo ausiliario
- Ingresso di un sistema di allarme esistente
- Nulla, se si usa solo l'avviso su Telegram

Con il comando dedicato è possibile invertire il funzionamento dell’uscita:
- Relè attivo durante l’allarme
- Relè attivo quando l’allarme è a riposo

La configurazione viene salvata in EEPROM e rimane memorizzata anche dopo lo spegnimento.

---

### Diagnostica durante l’installazione
La modalità diagnostica consente di verificare rapidamente il corretto collegamento tra sensore e relè.

Il comando `18` del menù fa seguire al relè lo stato dell’ingresso PIR. In questo modo l’installatore può controllare:
- Se il sensore cambia realmente stato
- Se il livello attivo è impostato correttamente
- Se il relè è normalmente aperto o normalmente chiuso
- Se l’eventuale inversione dell’uscita è configurata correttamente

La modalità diagnostica si interrompe semplicemente digitando `Q`.

---

### Notifiche Telegram
In caso di intrusione, il sistema può inviare automaticamente un messaggio Telegram.

Sono supportate:
- Notifica dell’allarme 
- Invio su comando di un messaggio di prova
- Promemoria periodici durante un allarme prolungato
- Gestione di un secondo destinatario
- Abilitazione o disabilitazione dei messaggi Telegram (durante la messa a punto può essere utile)
- Configurazione separata del chat ID e del token bot per i due destinatari Telegram

Questa funzione consente di ricevere una segnalazione anche quando ci si trova lontani dal camper.

---

### Controllo Bluetooth
Il dispositivo integra una connessione Bluetooth BLE con interfaccia tipo UART.

Attraverso una app (quella Android è free) tipo BLE Bluetooth terminal è possibile:
- Inserire e disinserire l’allarme
- Consultare lo stato del sistema
- Modificare i parametri
- Avviare test
- Eseguire la diagnostica del sensore
- Configurare reti Wi-Fi e notifiche

La comunicazione BLE utilizza pairing protetto, autenticazione e PIN di accesso.

---

### Configurazione completa
Tutti i principali parametri sono configurabili dal menu setup:
- Rete Wi-Fi
- Password Wi-Fi
- Chat ID Telegram
- Token bot
- Ritardo di uscita
- Ritardo di ingresso
- Durata allarme
- PIN di sicurezza
- Nome Bluetooth
- Abilitazione Telegram
- Test sirena
- Test Telegram
- Secondo chat ID Telegram
- Secondo token bot
- Inserimento automatico all’avvio
- Test connessione Wi-Fi
- Livello attivo del PIR
- Diagnostica PIR su relè
- Inversione uscita relè

Le impostazioni vengono conservate nella memoria EEPROM con controllo CRC, per ridurre il rischio di utilizzare dati corrotti.

---

### Inserimento automatico
La funzione di auto-inserimento permette di attivare automaticamente l’allarme all’avvio del dispositivo.

È utile, ad esempio, quando anzichè usare il bluetooth si preferisce attivare il sistema tramite un interruttore o una chiave elettromeccanica nascosti; questo implica:
- Impostare tempo di uscita
- Impostare tepo di entrata

---

### Aggiornamento OTA
Quando viene attivata la modalità manutenzione, il firmware può essere aggiornato via Wi-Fi senza collegare fisicamente il dispositivo al computer.

L’aggiornamento OTA è protetto da autenticazione e consente di:
- Installare nuove versioni del firmware
- Correggere eventuali problemi
- Aggiungere nuove funzioni
- Effettuare manutenzione direttamente sul veicolo

---

### Affidabilità e sicurezza operativa
Il sistema include un watchdog hardware/software che controlla il corretto funzionamento del firmware e può riavviare il dispositivo in caso di blocco.

Il watchdog viene sospeso durante la configurazione manuale, evitando riavvii mentre l'utente sta lavorando nel menu, e viene riattivato al termine delle operazioni.

---

### Una piattaforma personalizzabile
Camper Alarm ESP32-C3 non è soltanto un semplice sensore con sirena: è una piattaforma configurabile per la sicurezza del veicolo.

Può essere adattata a:
- Camper
- Roulotte
- Van
- Rimorchi
- Piccoli locali tecnici
- Box e depositi
- Impianti di sicurezza personalizzati

La combinazione di sensori, relè, Bluetooth, Wi-Fi, notifiche Telegram, memoria permanente e aggiornamenti OTA offre una soluzione completa, flessibile e ampliabile.

---

### La sicurezza del tuo camper, sotto controllo
Con **Camper Alarm ESP32-C3** puoi sapere quando il sistema è attivo, ricevere una notifica in caso di intrusione, verificare l’impianto durante l’installazione e modificare la configurazione senza intervenire sul cablaggio.

Una soluzione compatta, intelligente e progettata per adattarsi alle esigenze reali di ogni installazione.

---

## English Version

# Camper Alarm ESP32-C3
## Smart security for campers, vans, and recreational vehicles

Protecting your camper means relying on a dependable, configurable system that is always ready to report unusual events. **Camper Alarm ESP32-C3** provides a compact and versatile solution for alarm control, with local management, Bluetooth, Wi-Fi, and Telegram notifications.

---

### Intrusion protection
The system monitors a PIR input or an existing alarm contact, automatically detecting when the sensor is triggered or the contact is opened.

The following settings can be configured:
- Active alarm level:
  - Alarm active when the input is `0` (0 volts)
  - Alarm active when the input is `1` (+12 volts)
- Exit delay before the alarm is armed
- Entry delay before the siren is activated
- Siren relay activation duration

This flexibility allows the device to work with normally open and normally closed sensors, as well as different electrical system configurations.

---

### Configurable relay
The relay output can be adapted to the connected device:
- Siren
- Flasher
- Engine immobilizer
- Warning light
- Auxiliary device
- Input of an existing alarm system
- None, if only Telegram notifications are used

The output can be inverted with a dedicated command:
- Relay active during an alarm
- Relay active while the alarm is idle

The setting is saved in EEPROM and retained when the device is powered off.

---

### Installation diagnostics
Diagnostic mode makes it easy to check that the sensor and relay are connected correctly.

Menu command `18` makes the relay follow the PIR input state. This lets the installer check:
- Whether the sensor changes state as expected
- Whether the active level is configured correctly
- Whether the relay is normally open or normally closed
- Whether output inversion is configured correctly

Enter `Q` to exit diagnostic mode.

---

### Telegram notifications
In the event of an intrusion, the system can automatically send a Telegram message.

Supported features:
- Alarm notifications
- Sending a test message on command
- Periodic reminders during a prolonged alarm
- Support for a second recipient
- Enabling or disabling Telegram messages (useful during setup)
- Separate chat ID and bot token configuration for the two Telegram recipients

This feature lets you receive an alert even when you are away from your camper.

---

### Bluetooth control
The device provides a Bluetooth BLE connection with a UART-style interface.

Using an app such as BLE Bluetooth Terminal (the Android app is free), you can:
- Arm and disarm the alarm
- Check the system status
- Change settings
- Run tests
- Diagnose the sensor
- Configure Wi-Fi networks and notifications

BLE communication uses secure pairing, authentication, and a login PIN.

---

### Full configuration
All main settings can be configured from the setup menu:
- Wi-Fi network
- Wi-Fi password
- Telegram chat ID
- Bot token
- Exit delay
- Entry delay
- Alarm duration
- Security PIN
- Bluetooth name
- Telegram notifications enabled
- Siren test
- Telegram test
- Second Telegram chat ID
- Second bot token
- Automatic arming at startup
- Wi-Fi connection test
- PIR active level
- PIR-to-relay diagnostics
- Relay output inversion

Settings are stored in EEPROM with CRC checking to reduce the risk of using corrupted data.

---

### Automatic arming
The auto-arming feature can arm the alarm automatically when the device starts.

For example, it is useful when you prefer to activate the system using a concealed switch or electromechanical key instead of Bluetooth. In this case:
- Set the exit delay
- Set the entry delay

---

### OTA updates
When maintenance mode is enabled, firmware can be updated over Wi-Fi without physically connecting the device to a computer.

OTA updates are protected by authentication and allow you to:
- Install new firmware versions
- Fix issues
- Add new features
- Perform maintenance directly on the vehicle

---

### Operational reliability and safety
The system includes a hardware/software watchdog that monitors firmware operation and can restart the device if it becomes unresponsive.

The watchdog is suspended during manual configuration to prevent restarts while the user is working in the menu, and is re-enabled when configuration is complete.

---

### A customizable platform
Camper Alarm ESP32-C3 is more than a simple sensor and siren: it is a configurable vehicle security platform.

It can be adapted for:
- Campers
- Caravans
- Vans
- Trailers
- Small utility rooms
- Garages and storage units
- Custom security systems

The combination of sensors, relays, Bluetooth, Wi-Fi, Telegram notifications, persistent memory, and OTA updates provides a complete, flexible, and expandable solution.

---

### Keep your camper secure
With **Camper Alarm ESP32-C3**, you can check when the system is armed, receive an intrusion alert, verify the installation, and change settings without modifying the wiring.

A compact, smart solution designed to adapt to the real-world needs of every installation.

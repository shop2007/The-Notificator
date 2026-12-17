# Telegram Notificator

Scheda basata su **ESP32-C3** che monitora un ingresso di allarme e invia
notifiche tramite Wi-Fi a Telegram. Può essere configurata per sensori PIR,
contatti magnetici o altri segnali compatibili; un'uscita a relè opzionale può
pilotare una sirena.

La configurazione e i comandi operativi sono disponibili da terminale Bluetooth
LE oppure da monitor seriale USB.

![Layout indicativo della scheda Telegram Notificator](IMG/pcb-layout.png)

## Funzioni

- Notifica Telegram in caso di intrusione o attivazione dell'ingresso.
- Inserimento e disinserimento tramite Bluetooth LE con PIN.
- Auto-inserimento all'avvio, utile con interruttore o chiave.
- Ritardi configurabili di uscita e ingresso e durata configurabile dell'uscita
  sirena.
- Messaggi periodici di stato (`LIVE MSG`) e promemoria dell'allarme con lo
  stato corrente del sensore.
- Configurazione di SSID e password Wi-Fi, Chat ID, token del bot, nome BLE e
  parametri dell'allarme.
- Aggiornamento firmware OTA in modalità manutenzione.

Se l'auto-inserimento è disabilitato, il firmware invia il messaggio `Reset`
all'avvio. Il comportamento puntuale può dipendere dalla versione firmware
installata.

## Scheda e collegamenti

La scheda usa un modulo ESP32-C3 Mini e un regolatore integrato. La
documentazione del progetto indica alimentazione nominale a 12 V DC e intervallo
ammesso di 6,5–36 V DC. Il relè per la sirena è opzionale.

![Scheda assemblata nel contenitore](IMG/notificator-box.png)

Verificare sempre serigrafie, polarità e revisione effettiva del PCB prima di
cablare.

## Schemi applicativi

I cinque schemi illustrano possibili applicazioni del Notificator. I collegamenti
sono indicativi e vanno verificati sul PCB e sui dispositivi effettivamente
utilizzati.

### Camper con sensore PIR

![Schema applicativo per camper con sensore PIR](IMG/wiring-pir-sensor.jpeg)

### Camper con contatto magnetico

![Schema applicativo per camper con contatto magnetico](IMG/wiring-magnetic-contact.png)

### Sensore PIR con sirena opzionale

![Schema applicativo con sensore PIR e sirena](IMG/schema-pir-con-sirena.png)

### Antifurto domestico

![Schema di collegamento a una centrale antifurto e alla sirena](IMG/schema-antifurto-domestico.png)

### Richiesta SOS con radiocomando

![Schema applicativo SOS con radiocomando](IMG/schema-sos-radiocomando.png)

> **Sicurezza:** il progetto è indicato per uso interno (IP20). Su un automezzo
> il collegamento all'impianto elettrico deve essere eseguito da personale
> competente e protetto da un fusibile adeguato (la documentazione del progetto
> indica 1 A). Non collegare direttamente all'ingresso segnali oltre i limiti
> previsti dal circuito.

## Firmware

Il repository firmware e le relative istruzioni sono disponibili in
[The Notificator](https://github.com/shop2007/The-Notificator/). Fare
riferimento ai file e alle release pubblicati lì per bootloader, firmware e
versioni aggiornate: questo README descrive il progetto hardware e l'uso, non
sostituisce le istruzioni specifiche della release.

Per la procedura documentata con Arduino IDE:

1. Collegare il modulo ESP32-C3 al computer tramite USB-C.
2. Selezionare la scheda **ESP32C3 Dev Module**.
3. Abilitare **USB CDC On Boot** e selezionare **Minimal SPIFFS (1.9MB APP
   with OTA/128KB SPIFFS)**, se richiesto dalla versione firmware.
4. Usare il monitor seriale a **115200 baud** per le operazioni via USB.
5. Seguire le istruzioni del firmware per programmare il bootloader e caricare
   il firmware applicativo.

## Prima configurazione

Preparare prima le credenziali del proprio router e configurare un bot Telegram
con BotFather. Avviare la chat privata con il bot (oppure aggiungerlo al gruppo
destinatario) e ricavare il relativo Chat ID.

Completare la configurazione dal menu del dispositivo, via BLE o USB:

| Opzione | Parametro |
| --- | --- |
| `1`, `2` | SSID e password Wi-Fi |
| `3`, `4` | Chat ID e token del bot Telegram |
| `5` | Ritardo di uscita (`DelayExit`) |
| `6` | Ritardo di ingresso (`DelayEntry`) |
| `7` | Durata sirena (`TimeAlarm`) |
| `8`, `9` | PIN di accesso e nome Bluetooth |
| `10`, `20` | Intervallo e modalità dei messaggi periodici |
| `15` | Abilita o disabilita l'auto-inserimento |
| `16` | Prova della connessione Wi-Fi |
| `17`, `19` | Livello attivo del sensore e polarità del relè |
| `12` | Invio di un messaggio di prova Telegram |

Per entrare nel menu inviare `S` seguito dal PIN a cinque cifre. Al primo avvio
il PIN predefinito deve essere sostituito prima di usare le funzioni protette.
Per inserire e disinserire l'allarme si usano rispettivamente `I` e `D`, seguiti
dal PIN. Consultare il manuale completo per la sintassi dei comandi e i dettagli
delle opzioni.

### Sequenza di allarme

Quando il sensore rileva un'intrusione, il firmware attende `DelayEntry`;
allo scadere attiva l'uscita sirena, invia la notifica Telegram e avvia il
conteggio di `TimeAlarm`. La notifica può quindi prolungare il tempo totale
durante il quale l'uscita resta attiva.

Il livello che rappresenta l'allarme è configurabile (`PIRLEVEL`). I messaggi di
promemoria riportano anche se il sensore risulta `Sensore in allarme` oppure
`Sensore a riposo`.

## Modalità OTA

L'aggiornamento OTA va usato solo nella modalità di manutenzione prevista dal
firmware e su una rete fidata. La procedura documentata usa HTTP non cifrato:
non esporre la pagina OTA a Internet o a reti non fidate e rimuovere il jumper
di manutenzione al termine.

## Protezione delle credenziali

- Non inserire nel repository token Telegram, Chat ID privati, password Wi-Fi,
  PIN, indirizzi MAC o stringhe di configurazione personali.
- Configurare i propri valori direttamente sul dispositivo; nel codice e negli
  esempi pubblici usare soltanto segnaposto.
- Se un token reale è stato pubblicato per errore, revocarlo con BotFather e
  generarne uno nuovo.

## WhatsApp

Il firmware può prevedere una compilazione alternativa per WhatsApp. Le
istruzioni, le credenziali e il servizio richiesto dipendono dalla specifica
versione e integrazione; questa guida si concentra sul percorso Telegram.

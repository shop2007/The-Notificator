**Telegram Notificator**

Notifica su Telegram (o Whatsapp) • v1.0 • 08/12/2026

Cosa fa Telegram Notificator:

- Manda una NOTIFICA SU TELEGRAM in caso di intrusione (antifurto di casa che suona)
- Manda una NOTIFICA SU TELEGRAM in caso di chiusura di un contatto (sensore Magnetico, sensore Pir, allarme di una apparecchiatura)
- Manda una NOTIFICA di SOS SU TELEGRAM premendo un pulsante su un ciondolo radiocomando, per chiedere aiuto
- Manda una NOTIFICA SU TELEGRAM di avviso in caso di caduta di un operatore che indossa un sensore “uomo a terra”
- Volendo, manda una NOTIFICA SU TELEGRAM periodica di ***SYSTEM-LIVE*** ogni un tempo prestabilito, sempre, oppure solo se il NOTIFICATOR SU TELEGRAM è inserito/allarmato

![wanot01 board.png](image.png)\
THE NOTIFICATOR PLUGIN

![](image.png)         ![](image.png)\
TELEGRAM NOTIFICATOR BOXED

LED GIALLO: SENSORE; LED  ROSSO: ALLARME/RELE’ SIRENA ; LED  VERDE:FUNZIONE\


Sommario

[1: Descrizione di NOTIFICATOR    3](#_Toc248412942)

[2: Funzioni disponibili    3](#_Toc248412943)

[2: Use Case    5](#_Toc248412944)

[3: UNBOXING ed inserimento parametri    9](#_Toc248412945)

[4: CONNESSIONI (Bluetooth e Cavo USB)    9](#_Toc248412946)

[5: Schema elettrico    12](#_Toc248412947)

[6: APPENDICE: TELEGRAM - IMPOSTAZIONI    13](#_Toc248412948)

[7: Aggiornamento firmware OTA    15](#_Toc248412949)

[8: Modificare i parametri    16](#_Toc248412950)

[9: Alcuni screen shot da terminale Bluetooth    19](#_Toc248412951)

[10: Attivare e disattivare il sistema da bluetooth    22](#_Toc248412952)

[11: Attivare e disattivare il sistema da chiave o interruttore    23](#_Toc248412953)

[12: Replicare il progetto: programmazione ESP32C3    23](#_Toc248412954)

[13: Replicare il progetto: HARDWARE    26](#_Toc248412955)

[BOM – elenco componenti    27](#_Toc248412956)

[14: Istruzioni veloci    28](#_Toc248412957)

[Comandi fuori dal menu    28](#_Toc248412958)

[Entrare nel setup    29](#_Toc248412959)

[Comandi del menu    30](#_Toc248412960)

[LED integrato    30](#_Toc248412961)

[Comandi 69 e 70 nel setup    31](#_Toc248412962)

[15: Dati tecnici    31](#_Toc248412963)

# <a id="_TocChapter1"></a><a id="_Toc245921342"></a><a id="_Toc248412942"></a>1: Descrizione di TELEGRAM NOTIFICATOR

“**Telegram Notificator**” è una board che a seguito di un comando di allarme (tipicamente di un sensore PIR o del 12v di una sirena), invia una NOTIFICA su Telegram (o volendo su Whatsapp, anche se sconsigliato). \
Per inviare notifiche su internet si appoggia ad un Router WiFi, a cui deve essere connesso. \
E’ basato sulla potente cpu ESP32-C3\
**Telegram** è gratuito e può notificare anche a gruppi di utenti.\
**Whatsapp** (deprecated) richiede un abbonamento al BOT di terza parte da 2 euro al mese, e si corre il richio di essere bannati dalle POLICY di Whatsapp, che tendono a bloccare i BOT, e si rischia anche di perdere l’account.

[↑ Torna all'indice](#_top)

# <a id="_Toc248412943"></a><a id="_TocChapter2"></a><a id="_Toc245921343"></a>2: Funzioni disponibili

**Inserimento o AutoInserimento:**  quando NOTIFICATOR è installato su un camper, il suo inserimento può essere fatto in diversi modi

- Da un interruttore a levetta nascosto (il NOTIFICATOR si inserisce appena viene alimentato se attiva l’impostazione AUTOINSERIMENTO) -\> Menù *15 AutoInserimentoAllarme*
- Da interruttore a chiave elettromeccanica (come sopra)
- Da cellulare via Bluetooth (il NOTIFICATOR è sempre alimentato ed il Bluetooth lo Inserisce e Disinserisce  con i comandi  I e D seguiti dal PIN a 5 cifre (esempio I12345 e D12345).\
  In questo caso (senza AutoInserimento attivo) arriva su Telegram anche la NOTIFICA di “RESET” del sistema.

**Tempi di ritardo e di allarme:** è possibile impostare alcuni tempi di ritardo, per evitare falsi allarmi in caso di attivazione con interruttore o chiave elettromeccanica. I ritardi sono:

- Tempo di uscita in secondi, può rimanere a 0 se si attiva da Bluetooth, facendolo da fuori mezzo -\> Menù *5 DelayExit*
- Tempo di ingresso in secondi -\> Menù *6 DelayEntry*
- Tempo di allarme in secondi, durata dell’allarme sirena (se presente) -\> Menù  *7 TimeAlarm*

**WiFi: SSID e PASSWORD:**  il NOTIFICATOR usa la connessione al WiFi per mandare messaggi a Telegram o a Whatsapp;  se non c’è un Router WiFi disponibile, è possible sostituirlo con un cellulare  connesso ad internet, attivando la funzione “Router WiFi”

- Impostazione nome del router (SSID): Menù *1 SSID WiFi* (esempio Tim452201)
- Impostazione password del router:  Menù *2 Password WiFi* (esempio 399f9wkks7-u1)
- Test di connessione WiFi: Menù *16 Test connessione Wi-Fi*

**Telegram**:  per poter inviare messaggi a Telegram, il NOTIFICATOR deve conoscere il vostro id e il TOKEN di un BOT, che sarà quello che vi scrive. C’è un capitolo completo dedicato alle impostazioni di TELEGRAM.

- Impostazione del vostro id: Menù *3 Chat ID Telegram*
- Impostazione BOT  TOKEN: Menù *4 Bot token Telegram*
- Prova invio NOTIFICA a Telegram: Menù *12 Prova invio Telegram*

**Messaggio di SYSTEM-LIVE:**  in una parola “il BIP periodico sulle comunicazioni con gli astronauti”... è possibile ricevere una NOTIFICA periodica che ci assicura che il NOTIFICATOR è “vivo”. 

- Impostare se vogliamo “sempre” questa NOTIFICA, o solo quando abbiamo inserito/allarmato il NOTIFICATOR : *Menù 20 LiveMessage* , 1=sempre inviato, 0=solo a sistema inserito/allarmato
- Impostare il periodo in secondi di invio della NOTIFICA “LIVE”: *Menù 10 LiveMessage* , dove 0 significa non inviarlo mai, e 3600 significa invialo ogni ora

**PIN a 5 cifre**: Il pin (un numero a 5 cifre) si deve aggiungere ai comandi diretti;  questo è impostato a 11111 e alla partenza impone la sua modifica, per evitare l’uso improprio da parte di persone non autorizzate.  Se non si cambia non è possibile attivare il NOTIFICATOR

- Cambiare il PIN a 5 cifre: Menù *8 PIN5N*

Comandi diretti: sono comandi che si possono inviare  o da Terminale USB (cavo usb-c che unisce Notificator e PC)  o da Terminale Bluetooth. \
Ogni comando diretto si attiva con un carattere seguito dai 5 numeri del PIN.\
 I comandi diretti sono:  I D S L M P U

- I (I11111) = Inserisce/Attiva l’invio delle notifiche
- D (D11111) = Disinserisce/Disattiva l’invio delle notifiche
- S (S11111) = Setup, entra nel menù dei comandi
- L (L11111) = Lista dei comandi diretti
- M (M11111) = NOTIFICA immediata di prova a Telegram
- ? = Help, stampa l’elenco dei comandi diretti
- P (P11111) = Stampa la stringa su una sola linea dei parametri memorizzati
- U (U11111) = Accetta la stringa precedente, anche parziale, per modifica al volo dei parametri che si desidera cambiare

**BLUETOOTH**: è possibile fare operazioni da smartphone attivando la App “Terminale Bluetooth”. Il nome del dispositivo a cui ci dobbiamo connettere via Bluetooth è personalizzabile.

- Cambio Nome BLUETOOTH: Menù *9 Nome Bluetooth*

**HARDWARE**:  Ci sono varie impostazioni e test hardware fattibili nel Menù. 

- 11 Prova sirena (attiva per 1 secondo la sirena, per testare i cablaggi)
- 17 Allarme input PIR per livello 1 o 0 (seleziona lo stato di allarme in ingresso per 12v o per 0v)
- 18 Ripete allarme su relè (comando diagnostico per testare i cablaggi, si termina con Q)
    - Con ingresso a +12 (non allarme i led sono spenti
    - Con ingresso a 0 o aperto (allarme) il led giallo e quello rosso sono accesi
- 19 Inverte rele (decide se il relè sirena deve essere attivo per riposo o per allarme)

**LED E SEGNALAZIONI**: Il NOTIFICATOR espone 3 led 

- GIALLO –\> SENSORE:  indica in tempo reale lo stato del sensore PIR o switch MAGNETICO: Acceso significa allarme
- ROSSO -\> ALLARME: indica che NOTIFICATOR  è andato in allarme, la sirena (se presente) sta suonando; la NOTIFICA a Telegram è stata inviata
- VERDE -\> MULTI FUNZIONE:
    - 3 lampeggi all’avvio del sistema
    - Lampeggio ogni minuto: sistema Disinserito
    - Lampeggio ogni 5 secondi : sistema inserito
    - Fisso: connessione al WiFi o Bluetooth  in corso per invio NOTIFICHE

**AGGIORNAMENTO FIRMWARE OTA:** Consente di aggiornare il firmware: occorre inserire il Jumper JP1 (vedi capitolo dedicato) e connettere la scheda al PC tramite un cavo USB-C. 

**BLE MAC:** ci dice il MAC Bluetooth, in caso di difficoltà nel cercarlo da Terminale Bluetooth

<a id="_Toc248412944"></a>

# 2: Use Case

**Telegram Notificator** ha diversi usi possibili: 

1. Notifica di intrusione per CAMPER con sensore PIR\
                           ![C:\\Users\\lpaut\\AppData\\Local\\Packages\\5319275A.WhatsAppDesktop\_cv1g1gvanyjgm\\LocalState\\sessions\\57EE7236C2AF339894791B79304CB80F94A5A450\\transfers\\2026-47\\WhatsApp Image 2026-11-16 at 22.58.16.jpeg](image.jpeg)\

| ATTENZIONE: il collegamento di questo sistema su un automezzo va fatto<br> da personale formato.<br>Il 12v deve essere preso da un fusibile da 1 Amp. <br>Il sistema assorbe meno di 0.1 Amp. |
| --- |

\


1. Notifica di intrusione per CAMPER con Contatto Magnetico chiuso quando il magnete è vicino.\
                               ![](image.png)\

| ATTENZIONE: il collegamento di questo sistema su un automezzo va fatto<br> da personale formato.<br>Il 12v deve essere preso da un fusibile da 1 Amp. <br>Il sistema assorbe meno di 0.1 Amp. |
| --- |

\


\
\


1. Come 1 e 2 ma con aggiunta di sirena\
                     ![](image.emf)\

| ATTENZIONE: il collegamento di questo sistema su un automezzo va fatto<br> da personale formato.<br>Il 12v deve essere preso da un fusibile da 1 Amp. <br>Il sistema assorbe meno di 0.1 Amp. |
| --- |

\


1. Notifica di allarme in corso per Antifurto casalingo (connessione alla sirena locale)\
                ![](image.emf)\
2. SOS per anziani (azionata da radiocomando e schedina commerciale)\
               ![](image.emf)

[↑ Torna all'indice](#_top)

<a id="_TocChapter3"></a><a id="_Toc245921344"></a>

# <a id="_Toc248412945"></a>3: UNBOXING ed inserimento parametri  

Quando si alimenta il NOTIFICATOR la prima volta, è indispensabile impostare alcuni parametri. Questa operazione è fattibile da PC, connettendo la scheda con un cavetto USB-C + Monitor Seriale di Arduino, oppure con la APP Terminale Bluetooth. E’ possibile averlo pre-programmato con tutti i parametri.\
![](image.png)

PARAMETRI NECESSARI, MODIFICABILI DA TERMINALE  BLUETOOTH O CAVETTO USB-C + IDE MONITOR SERIALE

- NOME ROUTER WiFi (1)
- PASSWORD WiFi (2)
- NOME BLUETOOTH DI NOTIFICATOR (9)
- PIN DI ACCESSO (8)
- CHAT ID TELEGRAM (3)
- BOT  TOKEN TELEGRAM (4)
- AUTOINSERIMENTO (PER INSERIMENTO CON INTERRUTTORE/CHIAVE) (15)
- TEMPO DI RITARDO USCITA (5)
- TEMPO DI RITARDO INGRESSO (6)
- TEMPO ALLARME (SE È CONNESSA UNA SIRENA) (7)
- PERIODO LIVE MSG (10)
- QUANDO LIVE MSG (SOLO SE ARMATO O SEMPRE) (20)

# <a id="_Toc248412946"></a>4: CONNESSIONI (Bluetooth e Cavo USB) 

La connessione par cambiare parametri è fattibile o via Bluetooth (un po’ ferraginosa se si devono cambiare molti parametri, ma ottima per inserire/disinserire NOTIFICATOR con i comandi rapidi) oppure tramite PC+Cavo USB C, connesso direttamente a NOTIFICATOR .

- Modalità BLUETOOTH
    - Installare sullo smartphone la app ***Serial Bluetooth Terminal***
        - Per Android (si trova su Google Play)\
          ![](image.png)
    - Avviare la APP
    - Tap sul TOAST (tre lineette in alto a sinistra)
    - Devices -\> Bluetooth LE -\> SCAN\
                ![](image.png)
    - Cerca “***CAMPER ALARM***” , o il nome nuovo se è stato cambiato con comando (9)
    - Alla richiesta di associazione accettare, usando come PIN di associazione che hai ricevuto (appena programmata la scheda il PIN è ***633663)***
    - Se la connessione va a buon fine, ci viene chiesto un nuovo PIN di 5 cifre (a meno che non sia già stato cambiato/inserito in precedenza)\
- Modalità PC+Cavo USB C
    - Scaricare ed installare Arduino IDE da [https://www.arduino.cc/en/software/](https://www.arduino.cc/en/software/)\
      ![](image.png)
    - Eseguire il programma
    - Connettere NOTIFICATOR con cavo USB C al PC
    - Arduino ide -\> Tools -\> Port (selezionare la porta esatta)

![](image.png)   ![](image.png)

    - Aprire Monitor Seriale a 115200 baud

- Azioni comuni ad entrambi i modi (via cavo USB è notevolmente più semplice)
    - L’utente ultimo deve:
        - Installare/avviare TELEGRAM
        - In TELEGRAM scrivere lo USER ID del BOT
        - Premere su **AVVIA** (questo autorizza il BOT a comunicare con l’utente ultimo)
    - Cambiare PIN : entrare nel menù con Sxxxxx (sostituire xxxxx con il PIN a 5 cifre) e poi comando  (8)
    - Eseguire i comandi (1), (2) e poi (16) per verificare la connessione WiFi
    - Eseguire i comandi (3), (4) e poi (12) per verificare la correttezza dei parametri TELEGRAM
    - Se si vuole il LIVE-MSG impostare il periodo in secondi (10)
    - Impostare se il LIVE-MSG lo si vuole sempre o solo quando attivato (20)
    - Se l’attivazione è fatta con chiave/interruttore nascosto impostare i tempi di ritardo (5) (6) e (15)
    - Se è presente la sirena impostare quanto tempo deve suonare (7)
    - Volendo è possibile cambiare nome dispositivo BLUETOOTH (9)
    - E’ possibile far suonare la sirena per 1 secondo (11)
    - Se l’allarme non è sensore con circuito aperto, ma chiuso, invertirlo con il comando (17)
    - Se si vuole relè a riposo=allarme invertirlo con il comando (19)
    - E’ possibile per debug delle connessioni, connettere direttamente l’input PIR con il led ROSSO (che è il relè sirena) in modo temporaneo, si  termina con Q , comando (18)

[↑ Torna all'indice](#_top)

# <a id="_TocChapter11"></a><a id="_Toc245921352"></a><a id="_Toc248412947"></a>5: Schema elettrico

![](image.emf)

[↑ Torna all'indice](#_top)

# <a id="_TocChapter14"></a><a id="_Toc245921355"></a><a id="_Toc248412948"></a>6: APPENDICE: TELEGRAM - IMPOSTAZIONI

Per poter inviare messaggi a Telegram, il NOTIFICATOR deve conoscere il vostro id ed il TOKEN di un BOT (un utente robotizzato), che sarà quello che vi scrive

Di seguito le operazioni necessarie per impostare TELEGRAM

- Installare TELEGRAM
    - Si installa sullo smartphone da Google Play Store o Apple Play Store
    - Si crea un account e si è subito operativi
- Individuare il proprio ID (un numero di 10 cifre tipo 0987654321 )
    - Apri Telegram
    - Nella form di ricerca scrivi @myidbot
    - Apri il BOT chiamato IDBot (quello con impronta digitale blu... ATTENZIONE, ce ne sono molti **falsi**)\
      ![](image.emf)
    - Digita o premi su /start
    - Digita o selezione **/getid**
    - Il BOT ti risponde con un messaggio contenente il tuo ID numerico di 10 cifre che devi salvarti in qualche posto per poi scriverlo sul NOTIFICATOR  con il comando: 3 Chat ID Telegram
- Creare il BOT (è un utente automatico che ti invierà i messaggi), ed individuare il suo TOKEN, che è un codice composto da: 10 cifre, un carattere ” :” , ed altri caratteri:\
  esempio  7144933456:AAH\_x9kLm2arcUvWxYz123456
    - Apri Telegram
    - Nella form di ricerca scrivi BotFather ; ATTENZIONE, ce ne sono molti falsi: seleziona esattamente questo\
       ![](image.png)
    - Invia un messaggio con il testo: /newbot
    - Ti verrà chiesto un BOT NAME,  mettine uno che ricorderai facilmente, tipo ***BOT-LUCIO-777***, (sarà il mittente delle notifice e dei messaggi di allarme)
    - Ti verrà chiesto uno UserId di questo BOT **che deve terminare con** **bot**: mettine uno casuale, non indovinabile facilmente, tipo **LuXXiox7k2923abc000bot**
    - Nel messaggio di risposta leggerai subito il **TOKEN** (7144933456:AAH\_x9kLm2arcUvWxYz123456) che devi salvarti in qualche posto per poi scriverlo sul NOTIFICATOR  con il comando: 4 Bot token Telegram
    - Uscire da questo BOT
    - Digitare lo UserId precedentemete impostato (**LuXXiox7k2923abc000bot**), hai aperto una chat con il bot
    - Premere **START** per autorizzare il BOT a mandarti messaggi

Per ricevere NOTIFICHE su **un solo utente** è tutto pronto, salta il resto del capitolo

Se invece si desidera ricevere le NOTIFICHE in **più persone** è necessario che queste facciano parte di un GRUPPO

- Da TELEGRAM crea un **GRUPPO**
    - Premi i **tre puntini** in alto a destra
    - Seleziona **Nuovo Gruppo**
    - Tu lo hai creato e sei già nel gruppo, seleziona un secondo utente tra i tuoi contatti
    - Ora il gruppo ha **due** membri
    - Dai al gruppo il nome che preferisci, tipo **Antifurto\_Luc33**
    - Imposta “Autoelimina i messaggi 1 volta al giorno” o come meglio preerisci
    - Con **Aggiungi membri**, aggiungi il BOT, digitando il suo UserId (***BOT-LUCIO-777***)
    - Ora il gruppo ha **tre** membri
    - Scrivi sul gruppo un messaggio qualsiasi, tipo /start oppure /id (serve per scrivere nel **report** del gruppo)
    - Un po di copia-incolla: recupera il **TOKEN** del BOT e sostituiscilo a \<TOKEN\>  in questa stringa: \
      [https://api.telegram.org/bot\<TOKEN\>/getUpdates](https://api.telegram.org/bot%3cTOKEN%3e/getUpdates)
        - ad esempio se il TOKEN  è  7144933456:AAH\_x9kLm2arcUvWxYz123456
        - la stringa diventa `
`**`https://api.telegram.org/bot`**7144933456:AAH\_x9kLm2arcUvWxYz123456**`/getUpdates`**
    - Incolla la stringa su un browser: apparirà un **report** riportante il numero negativo di id del gruppo (-54xxxxxx24)\
      ![](image.emf)
    - Il numero negativo inseriscilo in NOTIFICATOR  con il comando: 3 Chat ID Telegram
    - Prova subito il comando (12) per verificare che tutti i membri del gruppo ricevano il messaggio di prova

[↑ Torna all'indice](#_top)

# <a id="_Toc248412949"></a>7: Aggiornamento firmware OTA

E’ possibile aggiornare il firmware via WiFi

Impostare la giusta porta Com su Arduino IDE ed aprire il Monitor Seriale

| WiFi connesso: SSID e PASSWORD salvati in EEPROM.<br>Cerca e configura rete WiFi<br>Apri su Browser CROME: http://192.168.1.**5**/<br>Credenziali aggiornamento: user admin; password: PIN a 5 cifre |
| --- |

1. Inserire il jumper JP1
2. Scaricare lo sketch (file .bin) con gli ultimi aggiornamenti
3. Alimentare la scheda ed entrare nel menù con Sxxxxx (xxxxx è il pin) o da cavo USB o da Bluetooth
4. Verificare che sia connesso alla rete WiFi e leggere l’ip address (esempio 192.168.1.5)
5. Iniziare aggiornamento Firmware OTA:
    1. Aprire con CROME la pagina web [http://192.168.1.**5**](http://192.168.1.5)   (il numero 5 potrebbe cambiare)
    2. Inserire admin e PIN a 5 cifre e fare ACCEDI
    3. Da scegli file/sfoglia, puntare il file .bin scaricato\
       ![](image.png)
    4. Click su Aggiorna-Update ed attendere il riavvio\
       ![](image.png)

# <a id="_TocChapter10"></a><a id="_Toc245921351"></a><a id="_Toc248412950"></a>8: Modificare i parametri 

La modifica dei parametri di NOTIFICATOR è fattibile con diverse connessioni ed in diversi modi: 

**CONNESSIONI**:

- PC (con Arduino IDE o Teraterm a 115200 baud) -\> cavo USB connesso alla scheda
- Smartphone, con APP Terminale Bluetooth BLE

**MODALITA’**:

- Da MENU’, chiamando il comando voluto ed impostando il nuovo parametro
- Tramite i comandi “70 + 69”, che permettono di leggere ed riscrivere in un solo colpo una **SUPESTRINGA** con i parametri da modificare

**SUPERSTRINGA**: per costruire la SUPERSTRINGA il modo più veloce è:

- Entrare nel Menù con **Sxxxxx** (xxxxx=PIN)
- chiamare il comando 70: otterremo una SUPERSTRINGA **simile** a questa:

PIN=xxxxx;NEWPIN=;SSID=WINDTRE-6E9EF6;PASS=4brxxxxxxxxxxx1234;NOMEBLE=Alarme 44;CHAT\_ID=-549xxxxx24;BOT\_TOKEN=9170956028:AAHvfGTkw\_ZqNxxxxxxxxxxxKfgwL0;DELAYEXIT=120;DELAYENTRY=60;TIMEALARM=100;AUTOINSERIM=0;PIRLEVEL=0;RELAYINVERTED=0;DEBUG=0;TIMELIVEMSG=300;LIVEMESSAGEEVERY=1

- Con copia-incolla su un notepad possiamo eliminare dalla stringa i parametri che non vogliamo cambiare (mantenendo il PIN)\
  esempio per cambiare solo il nome Bluetooth\
  PIN=xxxxx; NOMEBLE=Casa Palermo
- Ora possiamo usare questa stringa con il comando 69 per cambiare quel parametro

\
**SITO WEB**: PER FACILITARE LA MANIPOLAZIONE/CREAZIONE DELLA **SUPERSTRINGA** 

- Collegarsi al sito [https://www.realmeteo.com/notificator\_config/](https://www.realmeteo.com/notificator_config/)
- Selezionare lingua, e tutti parametri o solo WiFi
- Il resto è abbastanza intuitivo

\
![](image.png)\
\
![](image.png)

![](image.png)

[↑ Torna all'indice](#_top)

# <a id="_Toc248412951"></a>9: Alcuni screen shot da terminale Bluetooth 

![](image.png)![](image.png)

![](image.png)  ![](image.png)![](image.emf)![](image.png)

# <a id="_Toc248412952"></a>10: Attivare e disattivare il sistema da bluetooth

L’operazione per attivare e disattivare il NOTIFICATOR da Bluetooth è la seguente:

- Occorre già aver installato il Terminale Bluetooth
- Occorre già aver fatto il PAIRING con NOTIFICATOR
- Selezionarlo nei DEVICES – BLUETOOTH LE\
  ![](image.png)\
- Oppure se è già aperto Click sull’ icona CONNETTI\
  ![](image.emf)\
- Per Inserire il sistema inviare Ixxxxx
- Per Disinserire il sistema inviare Dxxxxx
- Queste stringhe possono essere memorizzate in modo semplice, tenendo premuti a lungo i tasti MACRO del terminale\
  ![](image.emf)
- ...  inserendo le stringhe equivalenti\
  ![](image.emf)

# <a id="_Toc248412953"></a>11: Attivare e disattivare il sistema da chiave o interruttore

Se si vuole evitare il bluetooth si può usare un interruttore nascosto a levetta o a chiave che interrompe il 12 volts al NOTIFICATOR.

In questo caso occorre abilitare l’AUTOINSERIMENTO ed impostare i tempi di ritardo uscita e ingresso dai comandi Menù  5,6.

# <a id="_Toc248412954"></a>12: Replicare il progetto: programmazione ESP32C3 

Istruzioni e files : [https://github.com/shop2007/The-Notificator/](https://github.com/shop2007/The-Notificator/)

1. Connettere un modulo ESP32-C3 MINI ad un PC tramite un cavo USB-C
2. Impostare la giusta porta Com
3. Scaricare lo sketch Boot\_Notificator\_v04 da\
   [https://github.com/shop2007/The-Notificator/tree/main/Firmware/Boot\_Notificator\_v04](https://github.com/shop2007/The-Notificator/tree/main/Firmware/Boot_Notificator_v04)

1. Tramite Arduino IDE, programmare la ESP32\_C3 selezionando i seguenti paramentri
    - Tools-\> Board-\> ESP32C3 Dev Module
    - Tools-\> USB CDC OnBoot=Enabled
    - Tools-\> Partition Scheme-\>Minimal SPIFFS (1.9MB APP with OTA/128KB SPIFFS)
2. Aprire il monitor seriale a 115200 baud: si vedrà una cosa di questo tipo

| ESP-ROM:esp32c3-api1-20210207<br>Boot\_Notificator\_v02 - WiFi e OTA<br>MAC address ESP32-C3 (WiFi STA): xx:xx:0D:40:DB:A0<br>EEPROM cancellata (256 byte). PIN OTA 11111. Configura il WiFi.<br>Cerca e configura rete WiFi: scansione in corso...<br>1) martin router king  -61 dBm  protetta<br>2) WINDTRE-6E45r2  -62 dBm  protetta<br>3) iliadbox-607780  -64 dBm  protetta<br>4) Vodafone-A40071143  -67 dBm  protetta<br>Invia il numero della rete; 0 annulla. |
| --- |

- Prendere nota del MAC address
- Selezionare la rete WiFi desiderata
- Impostare la password WiFi
- Verificare che si connetta e prendere nota dell’indirizzo ip assegnato: si vedrà

| WiFi connesso: SSID e PASSWORD salvati in EEPROM.<br>Cerca e configura rete WiFi<br>Apri su Browser CROME: http://192.168.1.**5**/<br>Credenziali aggiornamento: user admin; password: 11111 |
| --- |

- Scaricare lo sketch (file .bin) con gli ultimi aggiornamenti da \
  [https://github.com/shop2007/The-Notificator/tree/main/Firmware](https://github.com/shop2007/The-Notificator/tree/main/Firmware)\
- **IMPORTANTE: ora montare la ESP32 sul pcb ed inserire il jumper JP1 per abilitare aggiornamento Firmware**
- \
  ![](image.emf)
- Riconnettere il modulo ESP32-C3 MINI ad un PC tramite un cavo USB-C
- Verificare con monitor seriale a 115200 baud che sia connesso alla rete WiFi
- Iniziare aggiornamento Firmware OTA:
    - Aprire con CROME la pagina web [http://192.168.1.**5**](http://192.168.1.5)   (il numero 5 potrebbe cambiare)
    - Inserire user admin e password 11111  e fare ACCEDI
    - Da scegli file/sfoglia, puntare il file .bin scaricato prima\
      ![](image.png)
    - Click su Aggiorna-Update ed attendere il riavvio\
      ![](image.png)
- Ora il chip è programmato.
- **IMPORTANTE: eliminare JP1 per ridurre il consumo di corrente**
- Aprire Arduino IDE – Monitor seriale: ci chiederà di cambiare subito il PIN a 5 cifre, in quanto quello di default (11111) no è ammesso
- Entrare nel Setup con S + PIN (esempio S12345)

| ESP-ROM:esp32c3-api1-20210207<br>File .ino: ESP32C3\_CAMPER\_xx.ino<br>MAC address ESP32-C3: xx:xx:0D:40:xx:xx<br>Task watchdog attivo<br>Configurazione EEPROM valida<br>1 SSID WiFi: WINDTRE-6Exxxx<br>2 Password WiFi: 4br6t9v3xxxxxxxxxxxxxx<br>3 Chat ID Telegram: -548xxxx<br>4 Bot token Telegram: configurato<br>5 DelayExit: 0 s<br>6 DelayEntry: 0 s<br>7 TimeAlarm: 0 s<br>8 PIN5N: protetto (invia il nuovo PIN quando richiesto)<br>9 Nome Bluetooth: Camper Alarm<br>10 TimeLiveMsg: 3600  s (0=disabilitato)<br>11 Prova sirena: 1 secondo<br>12 Prova invio Telegram<br>15 AutoInserimentoAllarme: DISABILITATO<br>16 Test connessione Wi-Fi<br>17 Allarme input PIR per livello 1 o 0: 1<br>18 Ripete allarme su rele (Q)<br>19 Inverte rele (0 ON su alarm - 1 ON a riposo): 0<br>BLE MAC: 3c:0d:0d:40:db:a2<br>BLE pairing protetto: usa il codice configurato nelle const<br>NimBLE UART: Camper Alarm<br>BLE protezione PIN: 0/10 tentativi errati, blocco di 60 s al limite<br>Cambia subito il PIN per evitare accessi non autorizzati. Digita S11111<br>CheckWiFi: Verifica connessione al router...<br>...........  <br>CheckWiFi: Connessione OK! IP: 192.168.1.5 |
| --- |

- Con il comando 3 impostare il “Chat Id” Telegram a cui devono essere spediti i messaggi:
    - se deve arrivare solo a un utente inserire il suo Chat Id  (un numero di 10 cifre tipo 65xxxxx150)
    - se deve arrivare a più persone, queste devono essere inserite in un gruppo, e si inserisce il Chat Id del gruppo (un numero negative di 10 cifre tipo -727xxxxx71
- Con il comando 4 impostare il TOKEN del BOT che è deputato a fare da ponte tra il chip e utente/gruppo (è una stringa tipo 925xxxxx10:AAGr5Uj6Nxtxxxxxxxxxxxxxxxxt8q0OYxIze  )
- Con il comando 12 provare ad inviare un NOTIFICA di allarme simulato che il BOT Telegram invierà all’utente/gruppo
- Con il comando 8 cambiamo il PIN a 5 cifre
- La configurazione di default è per inserimento via Bluetooth: se invece desideriamo inserirlo con un interruttore nascosto o a chiave, impostare l’autoinserimento con il comando 15; in questo caso impostare anche :
        - Comando 5 DelayExit: 0 s (Tempo di uscita , esempio 180 secondi)
        - Comando 6 DelayEntry: 0 s (Tempo di ingresso , esempio 180 secondi)
- Impostare 7 TimeAlarm: 0 s (Per quanto tempo suona la sirena (se collegata) , esempio 60 secondi)

<a id="_TocChapter4"></a><a id="_Toc245921345"></a>

<a id="_Toc248412955"></a>

# 13: Replicare il progetto: HARDWARE

La scheda Telegram Notificator ha alcuni componenti   NON MONTATI; abbiamo quindi componenti per:

1. scheda solo Notificator senza Sirena (componenti azzurri)
2. scheda con Relè per pilotaggio Sirena (componenti gialli)
3. scheda con componenti opzionali (altre funzioni non elencate qui)

Sulla scheda è possible montare sia componenti passivi SMD passo 1206, sia componenti PTH

![](image.emf)\


## <a id="_Toc248412956"></a>BOM – elenco componenti

| <a id="RANGEA1:C18"></a>**Reference** | **Qty** | **Valore** | **Alternativa** | **Note** |
| --- | --- | --- | --- | --- |
| C1,C3 | 2 | 22uF 50v diam 5mm | smd 1206 |   |
| C2,C4 | 2 | 100nF 50v | smd 1206 |   |
| D1 | 1 | 0 ohm | smd 1206 | cortocircuitare |
| D2,D4,D5 | 3 | LED 3mm (rosso, verde, giallo) | smd 1206 |  Lato saldature |
| D3 | 1 | 1N4148 | smd LL4148 |   |
| J1 | 1 | Conn p3.5mm serrafilo  |   | TE Connectivity  282834-3 |
| JP1 | 1 | 2 pin + Jumper P254 |   | berg |
| J5 | 1 | Conn p3.5mm serrafilo  |   | opzionale per sirena |
| K1 | 1 | Relè Y14H-1C-5DS |   | opzionale per sirena |
| Q1-Q2 | 1 | BC337 | BC817 | uno dei due |
| R1 | 1 | 6k8 1/4w | smd 1206 |   |
| R2 | 1 | 2k2  1/4w | smd 1206 |   |
| R7 | 1 | 2K2  1/4w | smd 1206 |   |
| R8 | 1 | 10K  1/4w | smd 1206 |   |
| R9,R10,R11 | 3 | 1K   1/4w | smd 1206 |   |
| U1 | 1 | TSR1-2450E |   |   |
| U2 | 1 | ESP32\_C3\_SUPERMINI\_16PIN |   |  |
| U2Z | 2 | STRIP FEM 8 P254 |  Precidip 801-87-050-10-001101<br>CONNFLY DS1002-03-1\*36131 | ZOCCOLO ESP32 ![](image.png) |
| J2,J3 | 0 | not installed |   |   |
| J4 | 0 | not installed |   |   |
| J6 | 0 | not installed |   |   |
| J7 | 0 | not installed |   |   |
| JP2,JP3 | 0 | not installed |   |   |
| RV1 | 0 | not installed |   |   |
| R3,R4,R6 | 0 | not installed | smd 1206 |   |
| R5 | 0 | not installed | smd 1206 |   |
|   |  |   |   |   |
| case  | 1 | box plastica 84 x 58 x 34mm  | https://www.amazon.it/dp/B09YRDR4CR |   |
| vite  | 2 | M2 L 3.7mm |   |   |
| vite  | 2 | M2 L 5.0mm |   |   |
| colonnino | 2 | M2 L 4.7mm |   | esagonale filettato |

[↑ Torna all'indice](#_top)

# <a id="_TocChapter6"></a><a id="_Toc245921347"></a><a id="_Toc248412957"></a>14: Istruzioni veloci

## <a id="_Toc248412958"></a>Comandi fuori dal menu

Collegarsi alla seriale USB (115200 baud) oppure al dispositivo BLE. I comandi I comandi principali richiedono il PIN attuale di 5 cifre, senza spazi:

- `Ixxxxx` — avvia il conto alla rovescia `DelayExit` con LED lampeggiante; allo scadere invia la notifica di inserimento e poi attiva il controllo PIR.
- Al rilevamento PIR, attende `DelayEntry` con LED lampeggiante; allo scadere invia la notifica d'intrusione e poi attiva la sirena per `TimeAlarm`.
- `Dxxxxx` — disattiva subito il controllo PIR e il relè sirena, poi invia subito la notifica `Sistema disinserito` (senza attendere `DelayEntry`).
- `Mxxxxx` — invia un messaggio di prova Telegram.
- `Lxxxxx` — mostra l'elenco dei comandi.
- `Sxxxxx` — apre il setup.
- `?` — non richiede il PIN; mostra un promemoria dei comandi.
- `Uxxxxx;SSID=rete;PASS=password;DELAYEXIT=30` — aggiorna i parametri senza aprire il menu. `12345` è il PIN attuale di 5 cifre; i parametri omessi o vuoti restano invariati. (Uguale al 69 nel Menù)
- `Pxxxxx` — stampa la configurazione corrente dopo aver verificato il PIN. (Uguale al 70 nel Menù)
- `Axxxxx` — prova a connettere il Wi-Fi con le credenziali salvate (attesa massima 15 secondi) e stampa l'indirizzo IP; disponibile anche via BLE.

In questi comandi, sostituire `xxxxx` con il PIN attuale. Su una configurazione nuova o ripristinata, se il PIN è ancora `11111`, all'avvio si può usare la seriale USB a 115200 baud oppure il terminale BLE. Via BLE, associare prima lo smartphone con il codice **`633663`**; quindi inviare il nuovo PIN di 5 cifre due volte, come due righe. Il firmware non procede finché i valori non coincidono e il salvataggio in EEPROM non riesce. Il PIN `11111` non è ammesso. Terminare i comandi `U` con Invio (LF o CRLF).

## <a id="_Toc248412959"></a>Entrare nel setup

Inviare `S` seguito dal PIN attuale di 5 cifre. Il setup mostra i valori correnti e attende i comandi. Per modificare un parametro, inviare il numero dell'opzione, attendere la richiesta e inviare il nuovo valore. Il valore viene salvato subito; non occorre un comando di conferma. Se il setup è stato aperto via BLE e non si invia nulla per 5 minuti, il setup si chiude e il client BLE viene disconnesso. Se non viene inviato alcun comando nei primi 2 secondi dall'ingresso nel menu, il monitor seriale USB riceve una sola volta `\r\n$\r\n`. Il PIN iniziale viene cambiato durante l'avvio tramite USB o terminale BLE; dopo il cambio il setup è disponibile normalmente. L'upload Web OTA usa HTTP senza cifratura: usalo solo su una rete fidata e isolata, perché le credenziali possono essere intercettate da altri client della rete. L'OTA resta disabilitato finché non cambi il PIN iniziale.

## <a id="_Toc248412960"></a>Comandi del menu

Questo manuale descrive la compilazione Telegram.

| Comando | Funzione / valore da inserire |
| --- | --- |
| `0` | Esce dal setup e riavvia la scheda. |
| `1` | Imposta SSID della rete Wi-Fi, massimo 50 caratteri. |
| `2` | Imposta la password Wi-Fi, massimo 50 caratteri. |
| `3` | Imposta il Chat ID Telegram numerico. |
| `4` | Imposta il bot token Telegram, massimo 64 caratteri. |
| `5` | Imposta il ritardo di uscita in secondi, da 0 a 999. |
| `6` | Imposta il ritardo di ingresso in secondi, da 0 a 999. |
| `7` | Imposta la durata dell'allarme in secondi, da 0 a 999. |
| `8` | Cambia il PIN; inserire esattamente 5 cifre. |
| `9` | Cambia il nome Bluetooth, massimo 24 caratteri. |
| `10` | Imposta `TimeLiveMsg` in secondi (`0` disabilita, `3600` invia LIVE MSG ogni ora). |
| `11` | Con allarme disinserito, attiva il relè/sirena per 1 secondo usando la polarità impostata nell'opzione 19. |
| `12` | Invia un messaggio di prova Telegram. |
| `15` | Abilita/disabilita l'inserimento automatico all'accensione; ogni uso inverte lo stato attuale. |
| `16` | Prova la connessione Wi-Fi con SSID e password salvati. |
| `17` | Sceglie il livello attivo del sensore PIR: `0` = LOW (predefinito), `1` = HIGH. |
| `18` | Con allarme disinserito, attiva il relè sirena quando il PIR è attivo (secondo `PIRLEVEL`); inviare `Q` per terminare. La sirena può suonare durante il test. |
| `19` | Salva in EEPROM lo stato di riposo del relè: `0` = `LOW`, attivazione `HIGH`; `1` = riposo `HIGH`, attivazione `LOW`. Si applica subito. |
| `20` | Telegram LIVE MSG: `0` solo quando l'allarme è inserito (predefinito), `1` anche da disinserito finché la scheda è alimentata. Richiede `TimeLiveMsg` diverso da `0`. |
|  |  |

## 

## <a id="_Toc248412961"></a>LED – significati

- Il led verde centrale (F come Funzione) , corrispondente al led blu della cpu ESP32\_C3
    - al reset lampeggia tre volte
    - durante una connessione Bluetooth resta acceso. Alla disconnessione si spegne
    - impulsi di stato: il led lampeggia ogni 5 secondi con l'allarme inserito  e ogni 60 secondi con l'allarme disinserito.
    - Durante `DelayExit` e `DelayEntry` il LED lampeggia a 1 Hz per il tempo relativamente impostato . Il lampeggio ha priorità sugli impulsi periodici finché il rispettivo ritardo è in corso.
- Led giallo (S come Sensore)
    - Ripete lo stato di allarme del sensore PIR, anche quando l'allarme è disinserito.
    - Si accende quando il livello letto corrisponde a `PIRLEVEL` (menu `17`).
    - Il test `18` fa seguire al relè sirena il livello attivo del PIR e mostra sulla seriale USB i cambi di livello e se corrispondono al livello configurato.
- Led rosso (A come Alarm)
    - Acceso in caso di allarme, e relè sirena attivo (con opzione `19=0`, `RELAY_PIN` resta normalmente `LOW` e va a `HIGH` durante l'allarme) per la durata impostata con `TimeAlarm` (menu `7`); con `19=1` i livelli sono invertiti (`HIGH` a riposo, `LOW` in attivazione). Anche le prove `11` e `18` rispettano questa polarità e possono azionare la sirena. Su una nuova configurazione, il livello PIR predefinito è `0` (LOW); un livello già memorizzato viene mantenuto.

L'opzione `10` richiede il valore di `TimeLiveMsg`. L'opzione `15` si applica immediatamente. Anche `11`, `12`, `16` e `18` avviano direttamente la relativa operazione. L'opzione `20` viene salvata in EEPROM; un record nuovo o non valido usa il valore predefinito `0`. Le altre opzioni richiedono un valore dopo averne inviato il numero. Se un valore non è valido, non viene salvato. In compilazione Telegram, se il comando `12` fallisce, la diagnostica mostra il codice HTTP o il motivo restituito da Telegram; per una chat privata, aprire il bot in Telegram e inviare `/start` prima della prova.

## <a id="_Toc248412962"></a>Comandi 69, 70 (e 71) nel menù

- `69`: inviare `69`, attendere la richiesta e poi inviare la riga dei parametri, ad esempio `PIN=12345;SSID=rete;PASS=password;DELAYEXIT=30`. Usare il PIN attuale.
- `70`: visualizza la stringa completa con la configurazione corrente, incluso `NOMEBLE` (nome Bluetooth).
- `71 (nascosto) `stampa il `BOT_TOKEN` ma solo sul monitor seriale USB (non via Bluetooth).

[↑ Torna all'indice](#_top)

<a id="_TocChapter7"></a><a id="_Toc245921348"></a>

\


# <a id="_Toc248412963"></a>15: Dati tecnici

\
Dimensioni box 60x49 mm, h36 mm

Dimensioni max con flange  107x49 mm

Interforo fissaggio 95.2 mm ; fori da 3,5mm\
\
Solo pcb 53x38 mm, h20mm

Protezione IP20 (solo per uso interno)

Tensione di alimentazione: 12vdc nominali (6.5-36 vdc)

Consumo di corrente @12v : 25mA disinserito/inserito;

Consumo di corrente con JP1 inserito (aggiornamento OTA attivo) @12v : 35mA 

Range input sensore (no allarme) : 10-14 vdc (per input 24v interporre resistore da 6k8 in serie)

Impedenza input sensore 9Kohm 

[↑ Torna all'indice](#_top)

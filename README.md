# StarLight · Sternenhimmel V3.4

16 Sterne mit dem Handy steuern, Lichtprogramme auswählen und das Abendlicht automatisch einschalten. Hier findest du die Software für den XIAO ESP32-C3 mit PCA9685. Die 3D-Druckdateien gibt es ausschließlich auf MakerWorld.

**Stand** · Für XIAO_ESP32C3 mit ESP32-Core 3.3.12 kompiliert. Der Praxistest dieser Version steht noch aus.

[Bedienung und Diagnose](Sternenhimmel_Web_V34/Anleitung.md) · [Datenquellen](Sternenhimmel_Web_V34/Ortsdaten.md)

## 1 · Was du brauchst

1. Für den Einstieg genügt ein Seeed Studio XIAO ESP32-C3 mit seiner Antenne, ein USB-C-Datenkabel und ein Computer. Ein reines Ladekabel funktioniert zum Programmieren nicht. Zum Bedienen reicht später ein Handy mit Browser. Für die Installation der Arduino-Software und des Boardpakets brauchst du einmal Internet.

2. Für den vollständigen Himmel brauchst du ein PCA9685-Modul mit 16 Ausgängen, 16 warmweiße 1,8-mm-LEDs, 16 Widerstände mit je 1 kΩ, isolierte Litze, Isolierung für Lötstellen, eine Holzplatte, Befestigungsmaterial und ein USB-Netzteil mit 5 V. Lege auch Lötkolben, Lötzinn und Multimeter bereit. Ein Mikrofon ist optional.

3. Beginne mit einem Stern. So kannst du die Software und die Polung prüfen, bevor du alle Kabel zuschneidest. Falls du noch nie gelötet hast, lass dir bei den Anschlüssen und der Kontrolle vor dem Einschalten helfen.

## 2 · Programmordner vorbereiten

1. Entpacke Sternenhimmel_Web_V34.zip vollständig. Unter Windows Rechtsklick → Alle extrahieren → Extrahieren. Alternativ kannst du bei GitHub über Code → Download ZIP das ganze Projekt entpacken. Suche darin den Ordner Sternenhimmel_Web_V34.

2. Öffne den Ordner. Dort müssen Sternenhimmel_Web_V34.ino, mehrere Dateien mit der Endung .h und der Unterordner src mit Ortsdaten.cpp liegen. Behalte Namen und Verzeichnisstruktur bei. Anleitung.md enthält weitere Bedienhinweise.

## 3 · Arduino IDE einrichten

1. Lade Arduino IDE 2 von https://www.arduino.cc/en/software/ für dein Betriebssystem herunter. Installiere und starte die Anwendung. Die IDE ist das Programm, das den Quellcode für deinen Controller übersetzt und überträgt.

2. Öffne Datei → Voreinstellungen (File → Preferences). Ergänze unter Zusätzliche Boardverwalter-URLs die folgende Adresse in einer eigenen Zeile. Bestehende Einträge stehen lassen. Bestätige mit OK.

3. https://espressif.github.io/arduino-esp32/package_esp32_index.json

4. Öffne links die Boardverwaltung (Boards Manager). Suche esp32. Wähle esp32 von Espressif Systems, Version 3.3.12, und klicke Installieren. Warte auf die Anzeige Installiert. Damit sind alle benötigten Bibliotheken vorhanden, auch die Ansteuerung des PCA9685 ist im Projekt enthalten.

## 4 · Board und Speicher auswählen

1. Öffne über Datei → Öffnen die entpackte Sternenhimmel_Web_V34.ino. Die anderen Dateien werden automatisch mitverwendet. Der Unterordner src ist in der IDE eventuell nicht als Reiter sichtbar.

2. Wähle unter Werkzeuge → Board → esp32 das Board XIAO_ESP32C3. Stelle anschließend unter Werkzeuge → Partition Scheme unbedingt Minimal SPIFFS (1.9MB APP with OTA/128KB SPIFFS) ein. Damit steht genug Speicher für das Programm mit Ortsdaten zur Verfügung.

3. Kontrolliere, soweit angezeigt, Flash Size = 4MB, USB CDC On Boot = Enabled, Core Debug Level = None und Erase All Flash Before Sketch Upload = Disabled.

4. Öffne den Reiter NetworkSetup.h. Ersetze bei SETUP_KEY nur StarLight123 zwischen den Anführungszeichen durch ein eigenes Kennwort aus 12 bis 63 Buchstaben und Ziffern. Speichere mit Strg+S und notiere das Kennwort. Es ist nur für die Einrichtung. Trage hier keine Heimnetz-Zugangsdaten ein. Teile deine geänderte Datei nicht öffentlich.

## 5 · Programm übertragen

1. Klicke zuerst auf den Haken oben links (Überprüfen). Dieser Schritt funktioniert ohne angeschlossenes Board. Der erste Durchlauf kann einige Minuten dauern. Warte auf die erfolgreiche Kompilierung. Bei einer roten Fehlermeldung hilft die Fehlerliste am Ende.

2. Stecke die Antenne bei abgezogenem USB-Kabel vorsichtig auf den passenden Anschluss des XIAO. Schließe das Board per USB direkt am PC an. Unter Werkzeuge → Port wählst du den neu hinzugekommenen Anschluss. In Windows heißt er z. B. COM5. Die Nummer ist bei jedem Rechner unterschiedlich.

3. Klicke oben auf den Pfeil nach rechts (Hochladen). Warte bis zum erfolgreichen Abschluss und ziehe das Kabel währenddessen nicht ab. Drücke bei Bedarf einmal kurz RESET. Das Board startet jetzt selbstständig.

## 6 · Mit dem Handy verbinden

1. Öffne beim ersten Start am Handy die WLAN-Liste und verbinde dich mit StarLight-Setup. Verwende dein Kennwort aus Schritt 4. Bei unverändertem Code lautet es StarLight123. Bestätige die Nachfrage, trotz fehlendem Internet verbunden zu bleiben.

2. Gib http://starlight.test/ direkt in die Adresszeile des Browsers ein. Falls die Seite leer bleibt, probiere http://192.168.4.1/ und schalte mobile Daten vorübergehend aus. Sobald die Bedienoberfläche sichtbar ist, läuft das Programm. Ohne LED-Treiber ist noch kein Licht zu erwarten.

3. Optional kannst du unter Einrichtung dein eigenes 2,4-GHz-WLAN auswählen und sein Kennwort eingeben. Nach erfolgreicher Verbindung schließt das Einrichtungsnetz. Verbinde das Handy wieder mit dem Heimnetz und öffne http://starlight.local/ oder die im Router angezeigte IP-Adresse des Geräts.

4. Die Steuerung nutzt lokales HTTP ohne eigene Benutzeranmeldung. Andere Teilnehmer im selben Netz können das Licht bedienen. Verwende nur ein vertrauenswürdiges Netz und richte keine Portfreigabe ein.

## 7 · Einen Stern anschließen

1. Ziehe das USB-Kabel ab. Arbeite nur an der 5-V-Seite eines fertigen USB-Netzteils. Der Elektronikplan V3.3 im MakerWorld-Paket zeigt die Anschlüsse. Die Belegung gilt auch für Software V3.4.

2. Verbinde XIAO 3V3 mit VCC des PCA9685, GND mit GND, D4 (GPIO6) mit SDA und D5 (GPIO7) mit SCL. OE muss auf GND liegen. Lass V+ frei und alle Adressbrücken offen (Adresse 0x40). Verwechsle VCC und V+ nicht.

3. Verbinde den 5V-Pin des per USB gespeisten XIAO über einen 1-kΩ-Widerstand mit dem Pluspol der ersten LED (Anode, normalerweise längeres Bein). Verbinde den Minuspol (Kathode) mit SIG0 des Treibers. Achte auf die Beschriftung der dreipoligen Stiftleiste. Jeder Stern braucht seinen eigenen Widerstand.

4. Prüfe die Polung, isolierte Lötstellen und mögliche Kurzschlüsse. Schließe erst dann USB an. Öffne die Bedienoberfläche und wähle unter Start das Programm Daueran bei 100 %. Beim ersten Start ist nur LED 00 freigegeben. Jetzt sollte der erste Stern leuchten.

## 8 · Sterne montieren und freigeben

1. Drucke zuerst den V12-Probestern mit der 0,2-mm-Düse und dem mitgelieferten Profil. Entferne die Stützen vorsichtig. Prüfe an einem Holzrest mit einer 5-mm-Probebohrung den Sitz von Zapfen und LED. Bei zu engem Sitz zuerst die Passung korrigieren. Drucke dann das 16er-Set und mit der 0,4-mm-Düse das Gehäuse V10.

2. Übertrage die Sternpositionen passend zu deiner Platte. Die Maße und Kabellängen der Montagezeichnung sind ein Beispiel. Beschrifte die Leitungen vor dem Verlegen. Ziehe USB wieder ab. Stecke die Sterne von vorn ein und setze die LEDs von hinten ein. Verbinde die restlichen LEDs wie in Schritt 7 jeweils über einen eigenen Widerstand mit 5 V und ihre Kathoden mit SIG1 bis SIG15.

3. Die Nummerierung beginnt bei null. S01 gehört zu LED 00 und SIG0, S02 zu LED 01 und SIG1, S16 zu LED 15 und SIG15. Prüfe alle Verbindungen vor dem Einschalten. Teste jeden Stern einzeln, bevor du den Deckel schließt.

4. Öffne Benutzerdefiniert, tippe die gewünschte LED an und schalte sie mit An/Aus ein. Wiederhole das für alle verwendeten Kanäle. Das Antippen allein wählt den Kanal nur aus. Wähle dann unter Start z. B. Funkeln und drücke Speichern. Trenne USB kurz und prüfe, ob die Auswahl nach dem Neustart erhalten bleibt.

## 9 · Abendlicht einstellen

1. Prüfe unter Automatik zuerst die Uhrzeit. Ohne Internet öffnest du nach einem Stromausfall die Bedienoberfläche einmal am Handy, damit die Uhr gestellt wird.

2. Öffne Automatik → Abendlicht. Aktiviere die Regel und lege die Zeiten fest. Wähle unter Beim nächsten Einschalten entweder Zuletzt manuell gewählt oder ein festes Programm. Drücke im Bereich Automatik auf Speichern.

3. Zum Testen wählst du eine Startzeit wenige Minuten in der Zukunft. Wähle davor auf Start das gewünschte Programm, etwa Funkeln, und schalte das Licht aus. Warte bis zur Startzeit und prüfe die aktiven Sterne. Stelle danach die gewünschten Zeiten wieder ein und speichere sie.

## 10 · Wenn etwas hakt

1. Kein Port sichtbar? Probiere ein anderes USB-Datenkabel und einen anderen Anschluss. Falls der Upload bei Connecting hängen bleibt, ziehe USB ab, halte BOOT beim Einstecken gedrückt, lasse BOOT los und wähle den Port nochmals aus. Lade erneut hoch und drücke anschließend kurz RESET.

2. Sketch too big oder Text section exceeds available space? Wähle das richtige Board und erneut Minimal SPIFFS aus Schritt 4. Bei No such file oder einem Fehler zu Ortsdaten den gesamten Ordner samt src neu entpacken.

3. Kein Einrichtungsnetz? Bei einem bereits eingerichteten Gerät im laufenden Betrieb BOOT 3 bis 5 Sekunden halten und loslassen. Achtung, ab 10 Sekunden löst das Loslassen einen Werksreset aus und löscht auch WLAN-Daten, Lichtprofile und Regeln.

4. Nur der erste Stern leuchtet? Prüfe die An/Aus-Schalter unter Benutzerdefiniert. Bleibt ein einzelner Stern dunkel, ziehe USB ab und tausche seine SIG-Leitung mit der eines funktionierenden Sterns. Lass beide Widerstände eingebaut. Wandert der Fehler mit dem Stern, prüfe LED, Polung und Leitung. Bleibt er am Ausgang, prüfe Kanalwahl, Lötstelle und Treiber.

5. Alle dunkel? Kontrolliere im spannungslosen Zustand die gemeinsame Masse, SDA und SCL, OE, die Versorgung und die SIG-Reihe. Weitere Diagnose und Hinweise zur Automatik stehen in Anleitung.md.

## Quellen

Ortsdaten von [GeoNames](https://www.geonames.org/) unter [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Die Daten wurden für die Suche auf dem Controller aufbereitet.

- https://wiki.seeedstudio.com/XIAO_ESP32C3_Getting_Started/
- https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html
- https://www.nxp.com/docs/en/data-sheet/PCA9685.pdf

# StarLight V3.4 · Sternenhimmel

## LED-Auswahl und Hauptprogramm

1. Unter **Benutzerdefiniert** einen Kanal antippen und mit **An/Aus** freigeben. Auswahl und Einschalten sind zwei getrennte Schritte. Die Schalter wirken sofort und das Hauptprogramm bleibt gewählt.
2. Unter **Start** das Lichtprogramm wählen. Seine Helligkeit, sein Tempo und sein Effekt gelten für alle eingeschalteten LEDs. Die Lichtwelle überspringt ausgeschaltete LEDs. Sternschnuppen wählen nur aktive Kanäle. Sind alle Schalter aus, bleibt der Himmel dunkel.
3. **Start → Speichern** sichert Programm und Kanalauswahl. Der frühere Regler für eine fortlaufende Anzahl entfällt. Beim Update zählen die gespeicherten LED-Schalter, auch wenn vorher eine andere Anzahl gewählt war. Auf einem neuen Controller ist nur LED 00 an.
4. Über **Einzelprofile starten** oder durch Ändern eines individuellen Effekts oder Reglers lassen sich die Einzelprofile wie bisher abspielen. Die Schalter gelten auch für Abend- und Nachtlicht. Die Automatik kann den aktiven Modus wechseln.

## Kanal 1 prüfen

**S02 = LED 01 = SIG1**. S01 liegt auf SIG0. Zum Vergleich beide einschalten und auf Start **Daueran** bei 100 % wählen. Im Bereich **Benutzerdefiniert** die betreffende LED antippen. Der PWM-Sollwert sollte 4095 betragen. Das bestätigt bei fehlerfreiem Bus die Ansteuerung, der Controller misst keinen LED-Strom.

Alternativ im seriellen Monitor bei 115200 Baud ein großes **T** senden. Der Test schaltet für fünf Sekunden nur SIG0 und SIG1 auf 4095, unabhängig von der Auswahl. Die normale Ausgabe läuft anschließend automatisch weiter. Mit **h** den Status abfragen. Die Maske zeigt die aktivierten Ausgänge als Bitfeld, z. B. 0x0003 für SIG0 und SIG1.

Bleibt ein Stern dunkel, USB ziehen und nur die beiden schwarzen Rückleitungen an den gelben SIG-Pins gegeneinander tauschen. Beide 1-kΩ-Vorwiderstände eingebaut lassen. Bleibt derselbe Stern dunkel, seine Rückleitung und Lötstellen prüfen. Bleibt der Ausgang SIG1 dunkel, auch mit dem funktionierenden Stern, den Pin, dessen Lötstelle, den 220-Ω-Modulwiderstand und die Leiterbahn zum Treiber prüfen. Zum Zurücktauschen USB erneut abziehen.

## Erster Test der Automatik

1. Mit **StarLight-Setup** verbinden. Das voreingestellte WLAN-Kennwort lautet `StarLight123`. Bei der Nachfrage, ob die Verbindung ohne Internet bestehen bleiben soll, im WLAN bleiben.
2. [Automatik](http://starlight.test/#auto) im Browser öffnen. Bei einer offenen älteren Seite einmal neu laden. Im Heimnetz ist die Seite über [starlight.local](http://starlight.local/#auto) erreichbar, sofern das Gerät mDNS unterstützt.
3. Die angezeigte Uhrzeit prüfen. Ohne Internet übernimmt der ESP32 nach dem Einschalten die Uhrzeit beim ersten Seitenaufruf. Im Heimnetz mit Internet gleicht er sie per NTP ab. Für Deutschland, Österreich und die Schweiz gilt MEZ/MESZ. Ohne Uhrzeit greift kein Zeitfenster.
4. Zum Testen **Ohne Mikrofon testen** wählen. Der Test läuft auch tagsüber und mit ausgeschaltetem I²S-Eingang. Er simuliert eine Auslösung, überspringt die Schallmessung und kehrt nach dem Abdimmen zum vorherigen Betrieb zurück. **Test stoppen** beendet ihn früher.
5. Die langsame Standardkurve braucht 6 Minuten und 30 Sekunden. Für einen schnellen Durchlauf die Zeiten vorübergehend auf 10 s Anstieg, 5 s Stille und 10 s Abstieg stellen. Anschließend **Zurücksetzen** wählen.

## Was wird gespeichert?

Gültige Änderungen werden beim Bedienen direkt an den Controller gesendet. Beim schnellen Ziehen an einem Regler werden Zwischenwerte zusammengefasst. Ein Wechsel des Lichtprogramms oder eine Änderung einer LED übersteuert die Automatik bis zur nächsten Schaltgrenze. Ändert man eine Zeitregel, wird die Automatik neu ausgewertet.

| Bereich | Speichern | Zurücksetzen |
|---|---|---|
| Start | Startprogramm, Parameter und An/Aus aller LEDs | Gespeichertes Startprogramm laden |
| Benutzerdefiniert | Aktuelle LED und die in diesem Tab geänderten Profile sichern. Wenn Einzelprofile laufen, werden diese zum Startprogramm | Gespeichertes Profil der ausgewählten LED laden |
| Automatik | Abendlicht, Standort und Kindermodus gemeinsam sichern | Gespeicherte Regeln laden und den Test beenden |

Beim Neustart gelten nur gespeicherte Werte. Nach einem Update die geöffnete Bedienseite neu laden. Standort, WLAN und gespeicherte Profile bleiben bei deaktiviertem Flash-Löschen erhalten.

## Abendlicht

Unter **Automatik → Abendlicht → Beim nächsten Einschalten** wählst du **Zuletzt manuell gewählt** oder ein festes Programm. Darunter steht der nächste Startmodus. **Speichern** behält die Auswahl nach einem Neustart. Eine Änderung nur an dieser Auswahl gilt ab dem nächsten Abendstart.

Der Controller merkt sich den zuletzt manuell aufgerufenen Lichtmodus auch bei einer Live-Auswahl. Aus, Nachtlicht und ein automatisches Programm ändern diesen Merker nicht. Die Startseite speichert Helligkeit, Tempo und Startprogramm weiterhin über Speichern. Bei Einschlafen gilt die aktuelle Einschlafdauer, sonst 30 Minuten.

Beim Update wird die bisherige Vorgabe Natürlich auf Zuletzt manuell gewählt umgestellt. Andere feste Programme bleiben erhalten. Für einen festen Start mit Natürlich wähle es erneut und speichere die Automatik. Lade eine bereits offene Webseite nach dem Update neu.


**Automatik → Abendlicht** einschalten. Ganzjährig oder eine Jahreszeit wählen und Startzeit, Ausschaltzeit und Programm einstellen. Ohne Standort gilt die eingestellte Uhrzeit. Die Vorgabe ist 20:00 bis 23:00 Uhr. Ein Zeitfenster darf über Mitternacht reichen.

### Standort wählen

1. **Automatik → Standort für den Sonnenuntergang** öffnen. Unter **Einrichtung** führt **Standort auswählen** direkt dorthin.
2. **Land** wählen. Deutschland, Österreich und die Schweiz sind hinterlegt. In der zweiten Liste ein **Bundesland** bzw. einen **Kanton** wählen. Das reicht in der Regel für ein Abendlicht. „Gesamtes Land“ nutzt eine gröbere Schätzung.
3. Wer eine genauere Zeit möchte, öffnet **Genauer einstellen · Ort oder PLZ**. Mindestens zwei Zeichen eingeben und den passenden Treffer antippen. Eine führende Null gehört zur deutschen PLZ. Die gewählte Region begrenzt die Treffer. Bei fehlenden Orten „Gesamtes Land“ wählen und in der Nähe suchen.
4. Über der Auswahl wird die berechnete Uhrzeit angezeigt. **Abendlicht** einschalten, Programm wählen und spätesten Start prüfen. Jede Auswahl wirkt sofort. **Speichern** hält sie über den Neustart hinaus fest. **Zurücksetzen** lädt den gespeicherten Stand des gesamten Automatikbereichs.
5. Mit **Nur Bundesland** bzw. **Nur Kanton** zur regionalen Zeit zurückkehren. **Entfernen** schaltet auf die feste Uhrzeit zurück. Die frühere manuelle Koordinateneingabe steht unter den optionalen Einstellungen zur Verfügung.

Die Ortslisten befinden sich auf dem ESP32. Die erste Suche nach einem Ort lädt die Liste des gewählten Landes vom Gerät. Der Browser verarbeitet Suchbegriffe lokal. Weder ein Kartendienst noch eine Standortfreigabe wird benötigt. Eine übernommene Auswahl wird an den ESP32 übermittelt. Ein bestehender, in V3 manuell hinterlegter Ort wird weiterverwendet.

Der frühere Zeitpunkt aus berechnetem Sonnenuntergang und spätestem Start gilt. Wenn kein Sonnenuntergang berechnet werden kann, greift die feste Zeit. Der ESP32 berechnet die Zeit lokal. Außerhalb der gewählten Jahreszeit bleibt das Abendlicht aus. Auf der Nordhalbkugel beginnt der Frühling im März, der Sommer im Juni, der Herbst im September und der Winter im Dezember.

Beispiel für 2026 bei ausreichend spätem Einschaltlimit, gerundet auf volle Minuten. Die Werte hängen vom hinterlegten Bezugspunkt ab.

| Auswahl | 21. Juni | 21. Dezember |
|---|---:|---:|
| Deutschland | 21:39 | 16:11 |
| Sachsen | 21:25 | 16:02 |
| 08056 Zwickau | 21:26 | 16:07 |

## Nachtlicht

**Kindermodus** und **I²S-Mikrofon** sind zunächst aus. Erst mit angeschlossenem Mikrofon beide Schalter aktivieren und das Schlafzeitfenster einstellen. Vorgabe ist 20:00 bis 07:00 Uhr. Bei gültigem Signal hat das Nachtlicht während der Schlafenszeit Vorrang. Den relativen Pegel im ruhigen Zimmer ablesen und die Schwelle mit etwas Abstand darüber einstellen. Die Skala von 0 bis 90 ist kein kalibrierter Schalldruckpegel.

| Einstellung | Verhalten |
|---|---|
| Zeitfenster | Die letzten 15 bis 60 Sekunden, standardmäßig 15 Sekunden |
| Sofort | Ein Messabschnitt von 0,1 Sekunden erreicht die Schwelle |
| Mittel | Insgesamt 3 Sekunden im Zeitfenster erreichen die Schwelle |
| Lang | Insgesamt 10 Sekunden im Zeitfenster erreichen die Schwelle |
| Sanft gedimmt | Langsam von 0 auf 4 % PWM in 90 Sekunden |
| Benutzerdefiniert | Die aktivierten Einzelprofile werden durch die Nachtkurve und deren Helligkeitsgrenze skaliert |
| Stille | Ab voller Helligkeit mindestens 120 Sekunden halten. Weitere qualifizierte Geräusche verlängern die Zeit |
| Abstieg | In 180 Sekunden langsam auf 0 dimmen. Bei erneuter Auslösung von der gerade erreichten Helligkeit aus aufblenden |

Die eingestellten Zeiten und das Maximum sind veränderbar. Es werden nur Signalpegel ausgewertet. Das System speichert oder überträgt keine Tonaufnahmen. Andere laute Geräusche können ebenfalls auslösen. Stille ist kein Nachweis für Schlaf. Die Funktion dient der Lichtsteuerung und ersetzt kein Babyfon.

### So zählt die Geräuschzeit

Der ESP32 berechnet aus jeweils 1.600 Messwerten den Effektivwert des Schalls ohne Gleichanteil. Jeder Abschnitt von 0,1 Sekunden, der die eingestellte Schwelle erreicht, zählt einmal. Ein sehr lauter kurzer Impuls zählt damit genauso viel wie ein gleich langer Abschnitt knapp über der Schwelle. Pausen bringen keine Zeit hinzu. Alle 0,1 Sekunden fällt der jeweils älteste Abschnitt aus dem gleitenden Zeitfenster.

Bei **Mittel** mit 15 Sekunden Fenster reichen z. B. 1 Sekunde Geräusch, 4 Sekunden Pause, 1 Sekunde Geräusch, 4 Sekunden Pause und noch 1 Sekunde Geräusch. Der dritte Abschnitt löst das Licht aus. Stille allein kann das Licht weder auslösen noch verlängern. Bei **Sofort** kann bereits ein einzelner kurzer Ton ausreichen.

Unter **Automatik → Kindermodus** zeigt der erste Balken den aktuellen Pegel. Der zweite Balken zeigt die gesammelte Zeit im Verhältnis zur eingestellten Auslösedauer. Änderungen an der Automatik, ein Test, manuelle Übersteuerung, ein Signalausfall oder das Ende der Schlafzeit leeren die Messhistorie. Die Messhistorie bleibt im Arbeitsspeicher. **Speichern** übernimmt die Einstellungen für den nächsten Start.

### Erster Test mit Mikrofon

1. Öffnung des Mikrofons frei lassen. Bei einer Schallöffnung auf der Platinenunterseite braucht sie Abstand zur Montagefläche oder ein passendes Loch.
2. Kindermodus und Mikrofon in einem aktiven Schlafzeitfenster einschalten. **Mittel** und **15 s** wählen. Die Schwelle knapp über den schwankenden Ruhepegel stellen.
3. Drei jeweils etwa 1,2 Sekunden lange Laute mit je 2 Sekunden Pause erzeugen. Der Zeitbalken soll über die Pausen stehen bleiben und beim dritten Laut 3 Sekunden erreichen.
4. Nach mindestens 15 Sekunden Ruhe soll die gesammelte Zeit wieder null sein. Das Licht folgt separat den eingestellten Zeiten für Anstieg, Stille und Abstieg. Nach dem Test die gewünschten Schlafzeiten einstellen und speichern.

## Vorgesehener Anschluss

Für ein externes I²S-Mikrofon mit 24-Bit-Daten im 32-Bit-Slot und linkem Kanal, etwa ein INMP441-Modul. Die tatsächliche Modulbeschriftung und Pinbelegung vor dem Anschließen prüfen. Stromlos verdrahten. Die I²C-Leitungen D4 und D5 für den PCA9685 bleiben unverändert.

| XIAO ESP32-C3 | Mikrofon |
|---|---|
| 3V3 | VDD / 3V3 |
| GND | GND und L/R für den linken Kanal |
| D1 · GPIO3 | SCK / BCLK |
| D2 · GPIO4 | WS / LRCLK |
| D3 · GPIO5 | SD / DOUT zum XIAO |

Vorgesehen sind 16 kHz und Philips-I²S. Das konkrete Mikrofon und seine Befestigung sind noch offen. Das Einlesen am echten Modul und die Schwelle müssen vor dem Einsatz geprüft werden.

## Wartung

- Die WLAN-Einrichtung ist im Setup-WLAN verfügbar. Nach der Einrichtung im 2,4-GHz-Heimnetz [starlight.local](http://starlight.local/) öffnen.
- Für den erneuten Einrichtungszugang bei laufendem Gerät BOOT etwa 3 bis 5 Sekunden halten und loslassen. Für einen vollständigen Werksreset BOOT mindestens 10 Sekunden halten und loslassen. Der Werksreset löscht auch WLAN-Daten, gespeicherte Lichtprofile und Regeln.
- Projektordner vollständig entpacken und den gleichnamigen Sketch in der Arduino IDE öffnen. Vorgesehen für XIAO_ESP32C3 und ESP32-Core 3.3.12. Den Unterordner **src** mit den Ortsdaten beim Kopieren mitnehmen. In **Tools → Partition Scheme** die Option **Minimal SPIFFS (1.9MB APP with OTA/128KB SPIFFS)** einstellen. Das Board hat 4 MB Flash. Der Wechsel von V3 muss per USB erfolgen. **Erase All Flash Before Sketch Upload** auf **Disabled** lassen. Die neue Aufteilung verkleinert den ungenutzten SPIFFS-Bereich und lässt den NVS-Bereich für Einstellungen unverändert. StarLight V3 verwendet für WLAN und gespeicherte Lichtwerte NVS. Im seriellen Monitor mit 115200 Baud liefert `h` den Status.

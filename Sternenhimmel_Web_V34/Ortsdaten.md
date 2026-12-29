# StarLight 3.1 · Ortsdaten und Näherung

## Datenherkunft

Die Orts- und Postleitzahldaten stammen von [GeoNames](https://www.geonames.org/) unter [Creative Commons Namensnennung 4.0 International](https://creativecommons.org/licenses/by/4.0/). Die Ortslisten wurden am 26. Dezember 2026 abgerufen.

- [Deutschland](https://download.geonames.org/export/zip/DE.zip) und [ergänzende Ortsnamen](https://download.geonames.org/export/dump/DE.zip)
- [Österreich](https://download.geonames.org/export/zip/AT.zip)
- [Schweiz](https://download.geonames.org/export/zip/CH.zip)
- [Feldbeschreibung und Lizenzhinweise](https://download.geonames.org/export/zip/readme.txt)

Die gelieferten Listen wurden für StarLight bearbeitet. Sie sind kein amtliches Verzeichnis. Änderungen betreffen das Filtern von Großempfängern in Deutschland, den Abgleich von Ortsnamen, das Entfernen doppelter Datensätze, die Zuordnung zu Regionen sowie Rundung, Umsortierung und Komprimierung. Stand dieses Pakets sind 16.291 deutsche, 18.769 österreichische und 4.525 Schweizer Einträge. Mehrere Orte können eine PLZ teilen. Orte mit mehreren PLZ können mehrfach erscheinen. Einzelne Einträge können fehlen, ungenau oder veraltet sein.

## Berechnung

Für jedes Land und jede Region wurden die frühesten und spätesten rechnerischen Sonnenuntergänge der enthaltenen Orte jeweils zur Sommer- und Wintersonnenwende verglichen. Als Referenz wird ein rechnerischer Punkt verwendet, der zu beiden Terminen möglichst nahe am jeweiligen zeitlichen Mittelpunkt liegt. Dieser Punkt ist unabhängig von der Landeshauptstadt. Die Minutenangabe in der Auswahl schätzt die räumliche Abweichung anhand der Ortsliste und mehrerer Sonnenstände. Die geografische Zuordnung war vor der ersten Einrichtung leer.

Bei Auswahl eines Treffers rechnet der Controller direkt mit dessen geografischen Werten. Die Uhrzeit basiert auf der [Näherung für den Sonnenstand von NOAA](https://gml.noaa.gov/grad/solcalc/solareqns.PDF) mit einem Zenitwinkel von 90,833 Grad. Zeitzone ist MEZ/MESZ. Die tatsächliche Dämmerung wird auch durch Gelände, Gebäude und Wetter beeinflusst. Das System misst keine Umgebungshelligkeit.

Die Ortslisten liegen als komprimierte UTF-8-Daten in src/Ortsdaten.cpp. Die Spalten enthalten PLZ als Text, Ort, Breite und Länge in Zehntausendstel Grad sowie die Nummer der Region im gewählten Land. Die Daten werden pro Land auf Anfrage an den Browser übermittelt. Die Offline-Vorschau enthält dieselben Daten direkt in der HTML-Datei.

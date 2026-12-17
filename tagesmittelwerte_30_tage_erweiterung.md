# Erweiterung: Tagesmittelwerte speichern und als 30-Tage-Diagramm anzeigen

## Ziel

Das Außenthermometer soll zusätzlich zur bisherigen Temperaturhistorie eine langfristige Übersicht über die letzten **30 Kalendertage** erhalten.

Dafür wird pro Tag ein Datensatz gespeichert:

- Tagesmittelwert
- Tagesminimum
- Tagesmaximum
- Kalenderdatum

Die Tageswerte werden später in einem eigenen Balkendiagramm dargestellt. Die bestehende Minutenhistorie und das bisherige Temperatur-Liniendiagramm bleiben davon getrennt.

## 1. Zeitbasis: WLAN und NTP

Der ESP32 soll eine WLAN-Verbindung nutzen, um seine Uhr per NTP zu synchronisieren.

- Zeitzone: `Europe/Berlin`
- Sommer- und Winterzeit sollen korrekt berücksichtigt werden.
- Ein Tag beginnt und endet nach lokaler Kalenderzeit, also um Mitternacht.
- Nach erfolgreicher Synchronisation läuft die Uhr auch bei einem vorübergehenden Ausfall der Internetverbindung weiter.
- Nach einem Neustart ohne WLAN kann die Uhr zunächst ungenau sein. Die Tagesstatistik soll trotzdem weiterlaufen; nach Wiederherstellung der Verbindung wird die Zeit synchronisiert.

Die genaue Behandlung einer zunächst unbekannten Uhrzeit nach einem Neustart muss bei der Implementierung berücksichtigt werden. Ein Datensatz darf nicht versehentlich dem falschen Kalendertag zugeordnet werden.

## 2. Tagesstatistik im RAM

Während des laufenden Tages sammelt der ESP32 die Messwerte und aktualisiert folgende Größen:

- `temperatureSum`: Summe der Temperaturmesswerte
- `sampleCount`: Anzahl der Messwerte
- `dailyMin`: niedrigste Temperatur des Tages
- `dailyMax`: höchste Temperatur des Tages
- `currentDate`: Datum, zu dem die aktuelle Statistik gehört

Der Tagesmittelwert wird berechnet als:

```cpp
dailyAverage = temperatureSum / sampleCount;
```

Die laufende Statistik liegt zunächst im RAM. Es wird nicht bei jeder einzelnen Temperaturmessung in den Flash geschrieben.

## 3. Regelmäßige Zwischensicherung im Flash

Damit ein Neustart nicht fast den gesamten laufenden Tag vernichtet, wird der aktuelle Zwischenstand regelmäßig gespeichert.

**Vorgeschlagener Abstand: alle 15 Minuten.**

Gespeichert werden mindestens:

- Datum des aktuellen Tages
- `temperatureSum`
- `sampleCount`
- `dailyMin`
- `dailyMax`
- Zeitpunkt der letzten Sicherung bzw. nötige Versions-/Integritätsinformationen

Beim Neustart wird dieser Zwischenstand geladen und die Tagesberechnung fortgesetzt. Bei einem Stromausfall gehen damit höchstens die Messungen seit der letzten erfolgreichen Sicherung verloren – bei einem 15-Minuten-Intervall also normalerweise höchstens ungefähr 15 Minuten.

Die Sicherung sollte robust erfolgen. Dazu gehören eine geeignete Dateistruktur und ein Schutz vor unvollständigen Schreibvorgängen, beispielsweise über eine temporäre Datei mit anschließendem Austausch. Die konkrete Umsetzung wird später festgelegt.

## 4. Tagesabschluss um Mitternacht

Beim erkannten Wechsel des Kalenderdatums wird der bisherige Tag abgeschlossen:

1. Tagesmittelwert aus Summe und Anzahl berechnen.
2. Tagesminimum und Tagesmaximum übernehmen.
3. Datensatz mit Datum in die 30-Tage-Historie einfügen.
4. Den ältesten Datensatz entfernen, falls bereits 30 Tage vorhanden sind.
5. Statistik für den neuen Tag zurücksetzen.
6. Den neuen Tageszustand speichern.

Ein Neustart kurz vor Mitternacht soll den bisherigen Tag nicht verlieren: Der letzte Zwischenstand liegt bereits im Flash. Nach dem Neustart kann der Tag anhand des Datums korrekt abgeschlossen werden, sobald die Uhrzeit zuverlässig bekannt ist.

## 5. Speicherung mit LittleFS

Für die dauerhafte Speicherung ist **LittleFS** auf dem ESP32-Flash vorgesehen.

Es werden zwei logisch getrennte Datenbereiche benötigt:

### A. Laufender Tag

Enthält den regelmäßig gesicherten Zwischenstand der aktuellen Tagesstatistik. Dieser Datensatz wird etwa alle 15 Minuten aktualisiert.

### B. Abgeschlossene Tageshistorie

Enthält die letzten 30 Tagesdatensätze mit:

- Datum
- Mittelwert
- Minimum
- Maximum

Bei 30 Datensätzen ist der Speicherbedarf sehr gering. Selbst mit Datum und Verwaltungsinformationen bleibt die Datenmenge im Bereich weniger Kilobyte.

Die abgeschlossenen Tageswerte und der Zwischenstand müssen so gespeichert werden, dass ein Neustart während eines Tageswechsels nicht zu doppelten oder verlorenen Tagesdatensätzen führt.

## 6. 30-Tage-Balkendiagramm

Die langfristige Historie bekommt ein eigenes Diagramm. Das bisherige Liniendiagramm bleibt für die kürzeren Zeiträume zuständig.

Vorgesehene Darstellung:

- Ein Balken pro Kalendertag
- Balkenhöhe entspricht dem Tagesmittelwert
- Tagesminimum und Tagesmaximum können zusätzlich als dünne vertikale Markierung dargestellt werden
- Zeitachse mit Datums- bzw. Monatsbeschriftung
- Temperaturachse in °C

Bei 30 Balken auf einer Diagrammbreite von ungefähr 132 Pixeln stehen im Mittel etwa 4,4 Pixel pro Tag zur Verfügung. Das ist ausreichend für schmale Balken mit kleinen Abständen.

### Monatsgrenzen markieren

Monatswechsel sollen durch einen **gelben vertikalen Strich** hervorgehoben werden.

Beim Zeichnen wird das Datum jedes Tages mit dem Datum des vorherigen Tages verglichen. Ändert sich der Monat, wird an dieser Stelle die gelbe Linie gezeichnet. Dadurch funktioniert die Markierung auch bei einem rollierenden 30-Tage-Fenster und Monaten unterschiedlicher Länge.

## 7. Geplante Umsetzung in kleinen Schritten

1. WLAN-Verbindung herstellen.
2. NTP-Zeit synchronisieren und Zeitzone `Europe/Berlin` konfigurieren.
3. Lokales Datum und Mitternachtswechsel zuverlässig erkennen.
4. Tagesstatistik aus den vorhandenen Temperaturmessungen aufbauen.
5. Tagesstatistik zunächst im RAM testen.
6. LittleFS einrichten und den laufenden Tageszwischenstand regelmäßig sichern.
7. Neustart testen: Zwischenstand laden und Tagesstatistik fortsetzen.
8. Tagesabschluss und 30-Tage-Historie persistent speichern.
9. Balkendiagramm zeichnen.
10. Monatsgrenzen gelb markieren und Datumsbeschriftung ergänzen.

## Abgrenzung zur bestehenden Historie

Die bisherige Temperaturhistorie bleibt bestehen und dient weiterhin den kurzen Diagrammzeiträumen (z. B. 1 Stunde, 6 Stunden, 24 Stunden und 7 Tage).

Die neue Tageshistorie ist eine zusätzliche, unabhängige Langzeitübersicht. Sie speichert nicht jede Einzelmessung, sondern nur die zusammengefassten Tageswerte.

## Noch zu beachten

- Flash-Schreibvorgänge sollen begrenzt bleiben; deshalb keine Speicherung bei jeder Messung.
- Das 15-Minuten-Intervall ist ein Startwert und kann später angepasst werden.
- Nach einem Neustart ohne verfügbare Zeitquelle muss verhindert werden, dass Messwerte einem falschen Tag zugeordnet werden.
- Der Tageswechsel und die Speicherung müssen auch dann konsistent bleiben, wenn der ESP32 genau während des Tagesabschlusses neu startet.

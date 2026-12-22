# Erweiterung: Wettervorhersage für 72 Stunden

## Ziel

Das Außenthermometer soll optional über WLAN eine Wettervorhersage abrufen und auf einer eigenen TFT-Seite darstellen.

Die Vorhersage soll die nächsten **3 Tage bzw. 72 Stunden** abdecken. Im Mittelpunkt stehen drei Größen:

1. Temperatur
2. Bewölkungsgrad
3. Niederschlagsmenge

Die Darstellung erfolgt als gemeinsames Zeitdiagramm. Temperatur und Bewölkung erhalten zwei getrennte Y-Achsen (links und rechts); der Niederschlag wird zusätzlich als Säulendiagramm dargestellt.

## 1. Datenquelle und WLAN

Als Datenquelle ist **Open-Meteo** vorgesehen.

- Abruf über eine Wetter-API.
- Für die geplante private Nutzung ist normalerweise kein API-Schlüssel erforderlich; die geltenden Nutzungsbedingungen sind vor der Umsetzung zu prüfen.
- Der Standort wird über geografische Koordinaten festgelegt.
- Die API liefert stündliche Vorhersagewerte.
- Für 72 Stunden entstehen ungefähr 72 Datenpunkte pro Messgröße.

Der ESP32 soll die Vorhersage regelmäßig über WLAN aktualisieren. Als erster Vorschlag gilt ein Abrufintervall von **3 Stunden**.

Wenn WLAN vorübergehend nicht verfügbar ist, soll die zuletzt erfolgreich empfangene Vorhersage im RAM erhalten bleiben und weiterhin angezeigt werden. Das Display soll kenntlich machen, wenn die Daten veraltet sind.

## 2. Gewünschte Wettergrößen

| Größe | Einheit / Wertebereich | Verwendung |
|---|---|---|
| Temperatur | °C | Temperaturkurve |
| Bewölkungsgrad | 0–100 % | Bewölkungskurve |
| Niederschlagsmenge | mm pro Stunde | Säulen |

Die Niederschlagsmenge ist von der Regenwahrscheinlichkeit zu unterscheiden: Sie beschreibt, wie viel Niederschlag für die jeweilige Stunde vorhergesagt wird. Eine Regenwahrscheinlichkeit kann später optional ergänzt werden, gehört aber zunächst nicht zum Kernumfang.

## 3. Diagramm auf dem TFT

Die Vorhersage erhält eine eigene Displayseite.

### Zeitachse

- Horizont: 72 Stunden
- Zeitliche Auflösung: eine Stunde
- Markierungen beispielsweise bei Jetzt, +24 h, +48 h und +72 h

### Zwei Y-Achsen

- **Linke Y-Achse:** Temperatur in °C. Der Bereich wird passend zu den Vorhersagewerten gewählt, mit sinnvoll gerundeten Grenzen.
- **Rechte Y-Achse:** Bewölkung in Prozent, fest von 0 bis 100 %.

Damit lassen sich Temperatur und Bewölkung gemeinsam darstellen, obwohl sie unterschiedliche Einheiten und Wertebereiche haben.

### Darstellung der drei Größen

- Temperatur: orangefarbene Linie.
- Bewölkung: blaue Linie oder blaue Fläche.
- Niederschlag: blaue Säulen am unteren Rand des Diagramms.

Für den Niederschlag wird eine eigene Skalierung benötigt, damit die Säulen nicht mit den beiden Kurven verwechselt werden. Die Skala kann klein und platzsparend dargestellt oder über eine Beschriftung der Niederschlagsmenge erläutert werden.

Die endgültige Aufteilung muss an die geringe TFT-Auflösung von 160 × 128 Pixel angepasst werden. Lesbarkeit hat Vorrang vor zu vielen Achsenbeschriftungen.

## 4. Datenhaltung auf dem ESP32

Die 72 Stunden werden im RAM zwischengespeichert.

Bei drei `float`-Werten pro Stunde ergibt sich:

- 72 Temperaturwerte
- 72 Bewölkungswerte
- 72 Niederschlagswerte
- insgesamt 216 `float`-Werte
- Speicherbedarf: 864 Byte, zuzüglich Zeitstempeln und Verwaltungsdaten

Die Vorhersagedaten sind von der lokalen Temperaturhistorie und der 30-Tage-Tagesstatistik getrennt.

Ein zusätzlicher Flash-Speicher für die Wettervorhersage ist zunächst nicht notwendig. Nach einem Neustart kann der ESP32 die Daten erneut über WLAN abrufen. Falls das WLAN nicht verfügbar ist, kann später optional eine zuletzt gespeicherte Vorhersage ergänzt werden.

## 5. Softwarestruktur

Wetterabfrage und Displaydarstellung sollen getrennt bleiben.

Vorgesehene Verantwortlichkeiten:

- WLAN-/Netzwerkverbindung: Verbindung zum lokalen WLAN bereitstellen.
- Wetterdaten-Modul: API-Anfrage ausführen und JSON-Antwort auswerten.
- Wetterdatenstruktur: 72 Stunden mit Temperatur, Bewölkung, Niederschlag und Zeitinformationen halten.
- TFTDisplay: Vorhersage auf der eigenen Displayseite zeichnen.

Die HTTP-Anfrage und JSON-Auswertung sollen nicht direkt in `main.cpp` oder in die Zeichenfunktion des Displays eingebaut werden.

Die Netzwerkabfrage darf Sensorabtastung und Mikrofon-Gestenerkennung nicht blockieren. Sie muss so umgesetzt werden, dass die laufenden Aufgaben des ESP32 möglichst wenig beeinträchtigt werden.

## 6. Verhalten bei Verbindungsproblemen

- Bei erfolgreichem Abruf werden die neuen 72-Stunden-Daten übernommen.
- Bei fehlendem WLAN bleibt die letzte Vorhersage im RAM erhalten.
- Der Zeitpunkt der letzten erfolgreichen Aktualisierung wird gespeichert.
- Auf dem Display wird das Alter der Vorhersage erkennbar gemacht.
- Falls noch nie Wetterdaten empfangen wurden, zeigt die Wetterseite einen entsprechenden Hinweis statt uninitialisierter Werte.

## 7. Einordnung in die Displayseiten

Als langfristige Zielstruktur sind folgende Seiten vorgesehen:

1. Aktuelle Außentemperatur
2. Temperaturhistorie (kurze Zeiträume bis 7 Tage)
3. Wettervorhersage (72 Stunden)
4. Tagesmittelwerte der letzten 30 Tage

Die Wettervorhersage ist eine zusätzliche Funktion und ersetzt weder die lokale Temperaturmessung noch die lokale Temperaturhistorie.

## 8. Geplante Umsetzung in kleinen Schritten

1. WLAN-Verbindung des Thermometers einrichten bzw. vorhandene Verbindung nutzen.
2. Standortkoordinaten festlegen.
3. Open-Meteo-Abfrage zunächst unabhängig vom TFT testen.
4. JSON-Antwort auswerten und die drei stündlichen Größen extrahieren.
5. 72 Datenpunkte in einer klar definierten Datenstruktur speichern.
6. Aktualisierungsintervall und Fehlerbehandlung implementieren.
7. Neue Displayseite mit Zeitachse und zwei Y-Achsen aufbauen.
8. Temperatur- und Bewölkungskurven zeichnen.
9. Niederschlag als Säulen ergänzen.
10. Darstellung auf dem 160 × 128 Pixel großen TFT optimieren.
11. Sicherstellen, dass Netzwerkzugriffe Sensorabtastung und Gestenerkennung nicht stören.

## Abgrenzung

Nicht Teil der ersten Version sind:

- Regenwahrscheinlichkeit
- Windgeschwindigkeit
- UV-Index
- Luftdruckvorhersage
- mehr als 72 Stunden Vorhersage
- dauerhafte Speicherung der Wettervorhersage im Flash

Diese Größen können später ergänzt werden, falls sich auf dem Display ein sinnvoller Nutzen ergibt.

## Wichtige technische Punkte für die spätere Umsetzung

- API-Einheiten und Zeitstempel explizit prüfen.
- Zeitzone und lokale Anzeigezeit konsistent mit der NTP-Zeitbasis konfigurieren.
- Bei fehlenden oder ungültigen API-Werten keine falschen Kurven zeichnen.
- Netzwerkzugriffe mit Timeouts und Fehlerbehandlung versehen.
- Keine langen blockierenden HTTP-/JSON-Verarbeitungsschritte in der normalen Sensor- und Mikrofon-Schleife ausführen.
- Temperatur und Bewölkung erhalten getrennte Y-Achsen; Niederschlag wird als Säule mit eigener, nachvollziehbarer Skalierung dargestellt.

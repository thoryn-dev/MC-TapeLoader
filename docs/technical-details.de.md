🇬🇧[English Version of Technical Details](/docs/technical-details.md)

# Technische Details

## Prinzipielle Funktionsweise

Das Programm verarbeitet HEX-Dateien und gibt diese als eine Audiospur auf der Soundkarte oder als WAV-Datei aus. Die Verarbeitung erfolgt in mehreren Schritten, die nachfolgend genauer beschrieben sind.

* **Verarbeiten der HEX-Datei:** Die HEX-Datei wird geöffnet und die Daten zeilenweise eingelesen. Dabei wird die korrekte Formatierung in der Datei geprüft, die Daten extrahiert und mit der mitgelieferten Prüfsumme verglichen, um auszuschließen, dass inkorrekte oder beschädigte Daten weiterverarbeitet werden. Danach wird der komplette Datenstrom in einem Puffer abgelegt.
* **Encodieren der Daten in eine Audiospur:** Zuerst wird geprüft, welche Plattform ausgewählt wurde, und danach wird der Datenpuffer an die entsprechende Logik der Plattform weitergereicht. Diese Logik übernimmt die Encodierung mit Hilfe der Audio-Encoder-Logik. Der Audio-Encoder nutzt einen I/Q-Modulator, um die entsprechenden Audiosignale zu erzeugen. Der Audio-Encoder stellt verschiedene Funktionen für Amplituden-, Frequenz- und Phasenmodulation und deren Kombinationen zur Verfügung. Damit ist der Encoder maximal flexibel und kann für viele unterschiedliche Protokolle und Plattformen genutzt werden. Die Audiospur wird mit einer Aussteuerung von 90 % erzeugt, um etwas Spielraum zu haben und Übersteuerung und Verzerrungen zu vermeiden. Die Audiospur wird in einem Float-Puffer mit dem Wertebereich -1.0 bis 1.0 abgelegt.
* **Ausgabe über die Soundkarte:** Die miniaudio-Bibliothek lädt den Audio-Puffer und gibt ihn optional über die Soundkarte aus. Die Wiedergabelautstärke kann über den Parameter `-g` von 0.0 bis -60.0 dBFS angepasst werden. Damit kann die Lautstärke an das konkrete Board angepasst werden.
* **Ausgabe in WAV-Datei:** Ebenfalls optional kann die Audiospur in einer WAV-Datei gespeichert werden. Dazu liest die miniaudio-Bibliothek den Audiopuffer aus, wandelt die Daten in das über die Parameter angegebene Format um und schreibt diese in die WAV-Datei. Damit kann die Audiospur archiviert oder auch auf anderen Geräten wiedergegeben werden.

## Datenprotokoll

Hier trage ich ein paar Informationen über die verschiedenen Datenprotokolle zusammen. Sie stammen aus Dokumentationen, entstanden bei Tests oder wurden durch Reverse Engineering in Erfahrung gebracht. Ich bin immer wieder auf undokumentierte Besonderheiten gestoßen und habe diese ebenfalls dokumentiert, um den Interessierten das Leben leichter zu machen.

Hier ist eine kurze Erklärung der verwendeten Begriffe:

* *CHK SUM* - Prüfsumme
* *DATA BLOCK* - Datenblock, welcher die Nutzdaten enthält
* *END ADR* - Endadresse des zu beschreibenden Speicherbereichs
* *END SYNC* - Abschließende Synchronisation nach Ende der eigentlichen Übertragung
* *LEAD SYN* - Synchronisierung am Beginn der Übertragung
* *LSb* - kleinstes signifikantes Bit
* *MID SYNC* - Eingefügter Block zur erneuten Synchronisierung
* *MSb* - höchstes signifikantes Bit
* *PROG NUM* - Programmnummer
* *START ADR* - Startadresse des zu beschreibenden Speicherbereichs
* *T* - Anzahl an vollen Perioden
* *TERM SIGN* - Terminierungsbyte, Signal oder Zeichen, um einen Block abzuschließen

### LC-80 (Mikroelektronik Erfurt)

* Bit-Reihenfolge: LSb first
* Byte-Reihenfolge: Little Endian
* Prüfsumme: 8 Bit modulo 256 (Checksum = sum(n Byte) modulo 256)
* Prüfbereich der Prüfsumme: Die Prüfsumme erstreckt sich nur über alle Datenbytes im Datenblock ohne die Header-Daten.
* Besonderheit: Die gesendete Adresse `END ADR` muss um eins höher sein als die ermittelte Endadresse der HEX-Datei (`END_ADR = HEX_END_ADR + 1`)
* Startbereich des RAMs: 0x2000

Bit-Kodierung:

* Audio-Signal Bit **logisch 0**: 2 kHz 12 Perioden gefolgt von 1 kHz 3 Perioden
* Audio-Signal Bit **logisch 1**: 2 kHz 6 Perioden gefolgt von 1 kHz 6 Perioden

Aufbau Datensatz:

```text

| LEAD SYNC | PROG NUM | START ADR | END ADR | CHK SUM | MID SYNC   | DATA BLOCK | END SYNC  |
| 1 kHz 4 s | 2 Bytes  |  2 Bytes  | 2 Bytes | 1 Byte  | 2 kHz 2 s  |            | 2 kHz 2 s |
```

### KIM-1 (MOS Technology)

* Bit-Reihenfolge: LSb first
* Byte-Reihenfolge: Little Endian
* Prüfsumme: 16 Bit modulo 65536 (Checksum = sum(n Byte) modulo 65536)
* Prüfbereich der Prüfsumme: Die Prüfsumme erstreckt sich über die Startadresse und alle Datenbytes im Datenblock.
* Besonderheit: Bei der Übertragung werden keine rohen Bytes gesendet, sondern die Entsprechung der Hex-Werte als ASCII-Zeichen. Bei einem Bytewert im Speicher von 0x2F wird ein ASCII-Zeichen '2' gefolgt von 'F' gesendet.

Bit-Kodierung:

* Audio-Signal Bit **logisch 0**: 4,968 ms (ca. 3623,188 Hz) 18 Perioden gefolgt von 2,484 ms (ca. 2415,459 Hz) 6 Perioden
* Audio-Signal Bit **logisch 1**: 2,484 ms (ca. 3623,188 Hz) 9 Perioden gefolgt von 4,968 ms (ca. 2415,459 Hz) 12 Perioden

Aufbau Datensatz:

```text

| LEAD SYNC  | TERM SIGN | PROG NUM  | DATA BLOCK | TERM SIGN | CHK SUM  | TERM SIGN  |
| 100x 'SYN' |   1x '*'  | 2 SIGNS   |            |   1x '/'  | 2 SIGNS  |  2x 'EOT'  |
```

### Profi-5E (Kammerer)

* Bit-Reihenfolge: LSb first
* Byte-Reihenfolge: Little Endian
* Prüfsumme: 8 Bit modulo 256 (Checksum = sum(n Byte) modulo 256)
* Byte-Paritätsbit: 1 = gerade Anzahl an Bits
* Prüfbereich der Prüfsumme: Die Prüfsumme erstreckt sich nur über alle Datenbytes im Datenblock ohne die Header-Daten.
* Besonderheit: Die gesendete Adresse `END ADR` muss um eins höher sein als die ermittelte Endadresse der HEX-Datei (`END_ADR = HEX_END_ADR + 1`)
* Startbereich des RAMs: 0x8000

Bit-Kodierung:

* Audio-Signal Bit **logisch 0**: 3 kHz 6 Perioden
* Audio-Signal Bit **logisch 1**: 2 kHz 4 Perioden

Aufbau Datensatz:

```text

| LEAD SYNC | PROG NUM | TERM SIGN |  MID SYNC   | START ADR | END ADR | DATA BLOCK | TERM SIGN |  END SYNC   |
| 1 kHz 7 s | 2 Bytes  | 3 kHz 4 T | 2 kHz 2,7 s |  2 Bytes  | 2 Bytes |            | 3 kHz 4 T | 2 kHz 2,3 s |
```

Aufbau Bitrahmen am Beispiel 0x81:

```text

|   PRE   | LSb |   |   |   |   |   |   | MSb | PARITY |  POST   |  POST   |
| immer 0 |  1  | 0 | 0 | 0 | 0 | 0 | 0 |  1  |    1   | immer 1 | immer 1 |
```

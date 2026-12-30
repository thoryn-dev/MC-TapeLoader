![Status](https://img.shields.io/badge/Status-Work%20in%20Progress-lightgrey.svg)
[![GitHub License](https://img.shields.io/badge/License-GPL_3.0_or_later-blue.svg)](LICENSE)
![C++ Standard](https://img.shields.io/badge/C%2B%2B-17%2F20-blue.svg)

🇬🇧[English Version of Readme](README.md)

# TapeLoader für verschiedene Mikroprozessor-Boards

<div align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/logos/logo-git-dark.svg">
    <source media="(prefers-color-scheme: light)" srcset="assets/logos/logo-git-light.svg">
    <img alt="Projekt Logo" src="assets/logos/logo-git-light.svg" width="450">
  </picture>
</div>

Ein Programm, um HEX-Dateien in Audiodateien umzuwandeln, um diese über die Audio-/Kassettenschnittstelle auf verschiedene Mikroprozessor-Boards zu übertragen. 

## Hintergrund

Mir ist vor längerer Zeit völlig unerwartet ein Profi-5E der Firma Kammerer zugelaufen. Durch Unachtsamkeit bin ich danach in das Rabbit-Hole der Einplatinen-Computer gerutscht. 😅 Ich habe mich etwas mit der Programmierung des Profi-5E beschäftigt. Danach habe ich auch andere Boards, wie den KIM-1 und LC-80, ins Auge gefasst. Alle Boards haben eins gemeinsam: die umständliche Eingabe des Programms über die integrierte Tastatur. Aber sie haben noch etwas gemeinsam, nämlich eine Kassettenschnittstelle, um Programme von einer Audioquelle zu laden.

Da kam ich auf die Schnapsidee, den Assembler-/HEX-Code am PC zu schreiben, in eine Audiodatei umzuwandeln und diese über die Soundkarte auf das Board zu übertragen. Dazu habe ich mich ausgiebig mit der Schnittstelle des Profi-5E beschäftigt und angefangen, ein Programm in C++ zu schreiben. Es war eher ein Quick-and-Dirty-Wochenendprojekt aus Spaß an der Freude. Nach einer anregenden Diskussion im [VzEkC e.V. Forum](https://classic-computing.de) folgten weitere Plattformen. Es ist nach wie vor ein Hobbyprojekt, aber ich dachte mir, dass dieses Programm für Mikroprozessor-Enthusiasten interessant sein könnte. Deshalb existiert dieses Repository. 

Work is still in progress. 👨🏻‍💻

## Features

- **Schlankes Programm:** Ein komplett über Parameter bedienbares Kommandozeilen-Werkzeug ohne externe Abhängigkeiten.
- **Verschiedene Übertragungsprotokolle:** Auswahl der Plattformen über Kommandozeilen-Parameter.
- **Verschiedene Übertragungswege:** Es kann eine **WAV**-Datei ausgegeben werden oder das Programm direkt über die **Soundkarte** übertragen werden.
- **Plattformunabhängige Audioausgabe:** Durch die Verwendung von [`miniaudio`](https://github.com/mackron/miniaudio) sind keine plattformspezifischen Systemfunktionen für die Ausgabe der Audiospur notwendig.
- **Unterstützte Plattformen:**
    - Profi-5E (getestet am Gerät)
    - KIM-1 (getestet mit [Retrofixer KIM-1 Emulator](https://retrofixer.it/en/kim-1/))
    - MPF-1 (noch nicht getestet)
    - LC-80 (getestet mit [JKCEMU Emulator](http://www.jens-mueller.org/jkcemu/))

Da ich selbst teilweise lange mit dem Verstehen der einzelnen Protokolle und dem anschließenden Testen und der Fehlersuche verbracht habe, habe ich die wichtigsten Erkenntnisse zu den einzelnen Board in der Datei [technical-details.md](docs/technical-details.md) dokumentiert. Leider sind nicht alle Beschreibungen sher aufschlussreich, wenn überhaupt welche vorhanden sind.

## 💻 VS Code IDE-Integration

Wenn du statt der manuellen Bedienung über die Kommandozeile lieber eine komplette, sofort einsatzbereite Entwicklungsumgebung nutzen möchtest, findest du hier die passende [Retro-Mikrocomputer VS Code Toolchain](https://github.com/thoryn-dev/MC-TapeLoader-VSCode-Toolchain):

* **Zero-Install & Plattformunabhängig:** Enthält bereits MC-TapeLoader sowie den Macroassembler AS (asl) für Linux und Windows.
* **Ein-Klick-Workflow:** Erzeuge HEX-Dateien, exportiere WAV-Dateien oder übertrage deinen Code per Klick auf die Statusleisten-Buttons (✓ Build, ↓ WAV, ➔ Upload) direkt auf dein Board.
* **Multi-CPU-Unterstützung:** Vorkonfiguriert für 8085 (Profi-5E), Z80 (MPF-1, LC-80) und 6502 (KIM-1) inklusive Syntax-Highlighting.

## ⚙️ Benutzung

Das Programm wird komplett über die Kommandozeile aufgerufen und bedient. TapeLoader wandelt die Eingabedatei (HEX-Datei) in eine Audiospur um. Diese Audiospur kann als WAV-Datei oder wahlweise direkt über die Soundkarte ausgegeben werden. TapeLoader zeigt verschiedene Metadaten zur Eingabedatei und zur Audioausgabe an. Im Fehlerfall werden auch Klartext-Meldungen zur Fehlerursache ausgegeben.

Durch die Übergabe von Kommandozeilen-Parametern kann das Verhalten von TapeLoader komplett gesteuert werden. TapeLoader kann mithilfe dieser Parameter auch in ein Skript oder eine IDE integriert werden, sodass der Datentransfer auf ein Mikrocomputer-Board komplett aus der IDE erfolgen kann.

⚠️ **Achtung:** Die Audiodaten werden vom Programm immer mit voller Aussteuerung generiert! Die Wiedergabe der umgewandelten HEX-Daten über Kopfhörer oder Lautsprecher kann bei nicht angepasster Lautstärkeeinstellung zu Gehörschäden führen.

### Kommandozeilen-Parameter

Ein Beispiel für den korrekten Aufruf:

```text
~$ ./TapeLoader -i program.hex -t 1 -s 48000 -r 8 -a
```

Der TapeLoader wird gestartet, verarbeitet die Datei `program.hex` im gleichen Verzeichnis, setzt die Plattform auf MPF-1, die Samplerate auf 48 kHz und die Auflösung auf 8 Bit. Der Parameter `-a` bewirkt, dass zusätzlich die Audiospur auf der Soundkarte ausgegeben wird.

Nachfolgend sind alle Parameter mit ihren möglichen Werten aufgeführt. Parameter, die bei Nichtübergabe einen Standardwert setzen, sind gekennzeichnet.

```text
-i, --inputfile <FILE>  Pfad zur HEX-Datei
-o, --outputfile <FILE> Pfad zur WAV-Datei
-t, --target            Wählt die Zielplattform aus, an die übertragen werden soll
                          0 = Profi-5E/50E (Standard)
                          1 = MPF-1
                          2 = KIM-1
                          3 = LC-80
-p, --programnumber     Programmnummer, die mitgesendet wird
-g, --gain              Lautstärke für die Soundkartenausgabe
                        im Bereich von 0.0 to -60.0 dBFS
                        (Standard: -10.0 dBFS)
-s, --samplerate        Abtastrate für die WAV-Ausgabedatei
                           22050 Hz
                           44100 Hz (Standard)
                           48000 Hz
                           96000 Hz
                          192000 Hz
-r, --resolution        Auflösung für die WAV-Ausgabedatei
                           8 Bit
                          16 Bit (Standard)
                          24 Bit
                          32 Bit
-a, --audioout          Gibt die Audiospur direkt auf der Soundkarte aus
-w, --wavfile           Speichert die Datenin ein wav Datei, auch eine direkte Ausgabe erfolgt
-d, --directout         Startet die Audioausgabe direkt ohne Rückfrage
-h, --help              Zeigt den Hilfetext zu den Parametern an
-v, --version           Zeigt die aktuelle Version des Programms an
```

Wird `-i` und `-o` nicht als Parameter übergeben, wird als Eingabedatei `data.hex` im gleichen Verzeichnis erwartet und die Ausgabedatei `data.wav` im gleichen Verzeichnis abgelegt.

### Rückgabe Statusmeldungen

TapeLoader gibt bei der Ausführung Statusmeldungen auf dem Terminal aus. Es gibt zwei Arten von Meldungen. Variante eins bezieht sich auf Dateien und gibt die Position (Zeilen- und Spaltennummer) des Fehlers in der Datei und einen Meldetext aus. Variante zwei gibt z.B. "Audio output" aus anstatt eines Dateinamens. Diese Meldung bezieht sich z.B. auf das Audio Interface. Nachfolgend findest du den genauen Aufbau der Rückgabe.

`[/build/profi_5e.hex]:(14)(0):error:Invalid HEX record length.`

- `[/build/profi_5e.hex]` - Datei in der der Fehler aufgetreten ist.
- `(14)(0)` - Die erste Zahl gibt die Zeilennummer an, die zweite Zahl die Spaltennummer.
- `error` - Art und Schweregrad der Meldung.
- `Invalid HEX record length.` - Ausführlicher Meldetext.

Es gibt 5 Arten des Schweregrades:

- `error` - Schwerwiegender Fehler, der zum Programmabbruch führt.
- `warning` - Eine Warnung, die nicht zum Programmabbruch führt.
- `info` - Eine Information, die in der IDE angezeigt werden soll.
- `message` - Allgemeine Meldung für den Benutzer die nur im Terminal ausgegeben werden
- `data` - Ausgabe von Daten zur Information oder weiteren Verarbeitung, wie z.B. die Metadaten der HEX-Datei.

---

## 🐞 Bekannte Fehler und fehlende Funktionen

- (Bug) Kein Laden von Programmen mit segmentierten Speicheradressen möglich.
- (Fehlende Funktion) Die Prüfsummenauswertung für die HEX-Datei lässt sich nicht ausschalten, um z. B. manuell geänderte Dateien zu laden.

## 🛣️ Roadmap

Auch wenn es im Moment nur ein Hobbyprojekt ist, gibt es doch ein paar Punkte, die ich noch erreichen will:

- das Programm stückweise bereinigen, gut strukturieren und verbessern
- vielleicht eine leichtgewichtige grafische Oberfläche hinzufügen
- neue Mikrocomputer-Plattformen hinzufügen
- ein Decoder für empfangene Daten um Hex-Daten vom Board zurücklesen zu können

Ich werde die Fortschritte in der [changelog](changelog.md)-Datei dokumentieren.

Zwei **Meilensteine** habe ich mittlerweile erreicht:

1. TapeLoader lässt sich sowohl für Linux als auch für Windows kompilieren und wurde bereits unter Windows getestet.
2. Mit der Einbindung der `miniaudio`-Bibliothek ist TapeLoader bei der Ausgabe der Audiospur unabhängig von systemspezifischen Funktionen.

---

## ⚖️ Lizenz und Urheberrecht

### Quellcode

Der Quellcode des Projekts ist unter der **GNU General Public License Version 3 (GPLv3)** lizenziert. Siehe die [LICENSE](LICENSE)-Datei für weitere Details.

### Dokumente und Bilder

Alle von mir erstellten Dokumentationen, Beschreibungen, Bilder und Grafiken (im Verzeichnis `docs/` und `assets/images`) sind unter der **Creative Commons CC BY-SA 4.0** lizenziert. Siehe die [LICENSE](CC-BY-SA-4.0)-Datei für weitere Details.

### Projekt-Logo

Die Projektlogos (im Verzeichnis `assets/logos/`) sind **urheberrechtlich geschützt © 2026 M. Fiedler (thoryn-dev)**. Alle Rechte vorbehalten.
Sie dürfen die Logos ohne ausdrückliche vorherige schriftliche Genehmigung weder kopieren, verändern, verbreiten noch verwenden, außer bei direkter Bezugnahme auf dieses Projekt (z. B. in Links oder Artikeln über dieses Programm).

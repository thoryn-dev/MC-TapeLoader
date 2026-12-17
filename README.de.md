![Status](https://img.shields.io/badge/Status-Work%20in%20Progress-lightgrey.svg)
[![GitHub License](https://img.shields.io/badge/License-GPL_3.0_or_later-blue.svg)](LICENSE)
![C++ Standard](https://img.shields.io/badge/C%2B%2B-17%2F20-blue.svg)

🇬🇧[English Version of Readme](README.md)

# TapeLoader für verschiedene Mikroprozessor Boards

<div align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/logos/logo-git-dark.svg">
    <source media="(prefers-color-scheme: light)" srcset="assets/logos/logo-git-light.svg">
    <img alt="Projekt Logo" src="assets/logos/logo-git-light.svg" width="450">
  </picture>
</div>

Ein Programm um HEX-Dateien in Audiodateien umzuwandeln um diese über die Audio/Kasettenschnittstelle auf verschiedene Mikroprozessor Boards zu übertragen. 

## Hintergrund

Mir ist vor längerer Zeit völlig unerwartet ein Profi-5E der Firma Kammerer zugelaufen. Durch Unachtsamkeit bin ich danach in das Rabbit-Hole der Einplatinen-Computer gerutscht. 😅 Ich habe mich etwas mit der Programmierung beschäftigt und mit anderen Boards wie dem KIM-1 und dem LC-80. Alle Boards haben eins gemeinsam, die umständliche Eingabe des Programms über die integrierte Tastatur aber sie haben noch etwas gemeinsam, nämlich eine Kassettenschnittstelle um Programme von einer Audioquelle zu laden.

Da kam die Schnapsidee auf, das Programm am PC zu schreiben, in eine Audiodatei umzuwandeln und diese über die Soundkarte auf das Board zu laden. Dazu habe ich mich ausgiebig mit der Schnittstelle des Profi-5E beschäftigt und angefangen ein Programm in C++ zu schreiben. Es war eher ein Quick and Dirty Wochenendprojekt aus Spaß an der Freude. Nach eine anregenden Diskussion im VzEkC Forum folgten weiter Plattformen. Es ist nach wie vor ein Hobby Projekt aber ich dachte mir das dieses Programm für Mikroprozessor Enthusiasten interessant sein könnte. Deshalb existiert dieses Repository. 

Work is still in progress. 👨🏻‍💻

## Features

- **Schlankes C++ Programm:** Bedienbar über die Kommandozeile
- **Verschiedene Übertragungsprotokolle:** Auswahl der Plattform über Kommandozeilenparameter
- **Verschiedene Übertragungswege:** Es kann eine `*.WAV` Datei ausgegeben werden oder das Programm direkt über die `Soundkarte` übertragen werden.
- **Unterstütze Plattformen:**
    - Profi-5E
    - KIM-1 (experimentell)
    - MPF-1 (experimentell)
    - LC-80 (experimentell)

## ⚙️ Benutzung

Das Programm wird über die Kommandozeile aufgerufen. Im gleichen Ordner wird die zu übertragende Datei `data.hex` abgelegt. Das Programm wandelt den Inhalt der Datei in die Audiodaten um und gibt diese als WAV-Datei aus. Zusätzlich kann auch die direkte Ausgabe über die Soundkarte erfolgen. Nach dem Umwandeln werden verschiedene Informationen zur Hex Datei und zur Audioausgabe angezeigt.

An das Programm können Kommandozeilen-Parameter übergeben werden um das verhalten zu steuern. Das Programm kann mithilfe dieser Parameter auch in ein Script oder eine IDE integriert werden, sodass ein Laden direkt aus der IDE erfolgen kann.

⚠️ **Achtung:** Die Audiodaten werden vom Programm immer mit voller Aussteuerung generiert! Die Wiedergabe der umgewandelten Hex-Daten, über Kopfhörer oder Lautsprecher kann, bei nicht angepasster Lautstärkeeinstellung, zu Gehörschäden führen.

### Kommandozeilen-Parameter

Ein Beispiel für den korrekten Aufruf:

```text
~$ ./TapeLoader -t 1 -s 48000 -r 8 -a
```

Hier sind alle Parameter mit ihren möglichen Werten aufgeführt. Es sind auch bereits geplante Parameter mit aufgeführt aber entsprechend gekennzeichnet.

```text
-i, --inputfile <FILE>  Pfad zur HEX-Datei (zukünftig)
-t, --target            Wählt die Zielplattform aus, an die übertragen werden soll
                          1 = Profi-5E/50E (standard)
                          2 = MPF-1
                          3 = KIM-1
                          4 = LC-80
-p, --programnumber     Programm Nummer, die mitgesendet wird (notwendig bei einigen Plattformen)
-s, --samplerate        Abtastrate für die WAV Ausgabedatei
                           44100 kHz
                           48000 kHz (standard)
                           96000 kHz
                          192000 kHz
-r, --resolution        Auflösung für die WAV Ausgabedatei
                           8 bit (standard)
                          16 bit
                          24 bit
                          32 bit
-a, --audioout          Gibt die Audiospur direkt auf der Soundkarte aus
-d, --directout         Startet die Audioausgabe direkt ohne Rückfrage
-h, --help              Zeigt den Hilfe-Text zu den Parametern an
-v, --version           Zeigt die aktuelle Version des Programms an

```

## 📝 Dokumentation

Ich werde versuchen die einzelnen Übertragungsverfahren in der Dokumentation festzuhalten, besonders die Punkte die ich per Reverse Engineering herausgefunden habe.

---

## 🐞 Bekannte Fehler und fehlende Funktionen

- (Bug) Kein Laden von Programmen mit segmentierten Speicheradressen möglich.
- (Bug) Das Programm überprüft die Kommandozeilen-Parameter nicht auf Plausibilität. Falsche Parameter können zum Absturz führen.
- (fehlende Funktion) Das Programm benutzt momentan fest den Dateiname `data.hex` und die Datei muss im gleichen Verzeichnis wie TapeLoader liegen.
- (fehlende Funktion) Das Programm gibt die Audiodatei immer im selben Verzeichnis mit dem festen Namen `data_out.wav` aus.
- (fehlende Funktion) Die Prüfsummenauswertung für die HEX-Datei lässt sich nicht ausschalten, um z.B. manuell geänderte Dateien zu laden.
- (fehlende Funktion) Es werden keine Standardwerte für Kommandozeilen-Parameter verwendet. Das heißt es müssen alle Parameter, die einen Wert übergeben beim Aufruf angegeben werden.
- (fehlende Funktion) Es werden keine ausführlichen Kommandozeilen-Parameter wie `--samplerate` erkannt.

## 🛣️ Roadmap

Auch wenn ich im Moment nur sporadisch an dem Projekt arbeite gibt es doch ein paar Punkte die ich erreichen will:

- das Programm stückweise bereinigen, gut strukturieren und verbessern
- das Programm Cross Plattform mit Linux und Windows machen
- Verwendung einer Bibliothek zur Audioausgabe ohne plattformabhängige Funktionen zu nutzen
- eine leichtgewichtige grafische Oberfläche hinzufügen
- neue Plattformen hinzufügen

Ich werde die Fortschritte in der [changelog](changelog.md) Datei dokumentieren.

---

## ⚖️ Lizenz und Urheberrecht

### Quellcode

Der Quellcode des Projekts ist unter der **GNU General Public License Version 3 (GPLv3)** lizenziert. Siehe die [LICENSE](LICENSE) Datei für weitere Details.

### Dokumente und Bilder

Alle von mir erstellten Dokumentation, Beschreibungen, Bilder und Grafiken (im Verzeichnis `docs/` und `assets/images`) sind unter der **Creative Commons CC BY-SA 4.0** lizensiert. Siehe die [LICENSE](LICENSE) Datei für weitere Details.

### Projekt Logo

Die Projektlogos (im Verzeichnis `assets/logos/`) sind **urheberrechtlich geschützt © 2026 M. Fiedler (thoryn-dev)**. Alle Rechte vorbehalten.
Sie dürfen die Logos ohne ausdrückliche vorherige schriftliche Genehmigung weder kopieren, verändern, verbreiten noch verwenden, außer bei direkter Bezugnahme auf dieses Projekt (z. B. in Links oder Artikeln über diese Bibliothek).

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
    - KIM-1
    - MPF-1

## 📝 Dokumentation

Ich werde versuchen die einzelnen Übertragungsverfahren in der Dokumentation festzuhalten, besonders die Punkte die ich per Reverse Engineering herausgefunden habe.

---


## 🛣️ Roadmap

Auch wenn ich im Moment nur sporadisch an dem Projekt arbeite gibt es doch ein paar Punkte die ich erreichen will:

- das Programm stückweise bereinigen, gut strukturieren und verbessern
- neue Plattformen hinzufügen
- eine leichtgewichtige grafische Oberfläche hinzufügen
- das Programm Cross Plattform mit Linux und Windows machen.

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

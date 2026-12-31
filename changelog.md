
# Changelog

All significant changes to the **TapeLoader** are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com) and this project adheres to [Semantic Versioning](https://semver.org).

## [Unreleased]

### Added
- 

### Changed
- 

### Deprecated
- 

### Removed
- 

### Fixed
- 

### Security
- 

---

## [v1.4.0]

### Added
- add silent preamble and epilogue to audio data to prevent data truncation
- implement new audio codec engine that utilize an I/Q modulator for more flexibility
- Audio output gain control via parameter (-g / --gain)

### Changed
- change default value of sample rate to 44100 Hz and resolution to 16 bit
- audio level in wav file limited to 90% of full scale to prevent clipping
- change signal form to sinusoidal to prevent overshot and ringing
- change terminal messages to fit IDE problem matcher

### Deprecated
- 

### Removed
- 

### Fixed
- fix KIM-1 tranfer protocol implementation and run test
- fix checksum calculation for LC-80 board and run test

### Security
- 

---

## [v1.3.0-beta]

### Added
- add command line parameter -i to choose input filename and path
- add command line parameter -o to choose output filename and path
- add validation check for command line parameters
- add support for long names in command-line parameters.
- add help text output on terminal with parameter '-h'
- add version text output on terminal with parameter '-v'

### Changed
- change audio playback from specific platform funktions to platform agnostic `miniaudio` library
- change command line parameter '-n' to '-p'
- change command line parameter '-p' to '-t'
- change command line parameter prefix from '/' to '-' and '--'

### Removed
- remove 4 second halt time after terminal status and error messages

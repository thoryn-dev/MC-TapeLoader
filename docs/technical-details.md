🇩🇪[Deutsche Version der Technischen Details](/docs/technical-details.de.md)

# Technical Details

## Principle of Operation

The program processes HEX files and outputs them as an audio track via the sound card or as a WAV file. The processing takes place in several steps, which are described in more detail below.

* **Processing the HEX file:** The HEX file is opened and the data is read line by line. During this process, the correct formatting in the file is verified, the data is extracted, and it is compared with the supplied checksum to prevent incorrect or corrupted data from being processed further. Afterward, the entire data stream is stored in a buffer.
* **Encoding the data into an audio track:** First, the program checks which platform has been selected, and then the data buffer is passed to the corresponding platform logic. This logic handles the encoding with the help of the audio encoder logic. The audio encoder uses an I/Q modulator to generate the corresponding audio signals. It provides various functions for amplitude, frequency, and phase modulation, as well as combinations thereof. This makes the encoder maximally flexible and allows it to be used for many different protocols and platforms. The audio track is generated at a 90% level to leave some headroom and avoid clipping and distortion. The audio track is stored in a float buffer with a value range from -1.0 to 1.0.
* **Output via the sound card:** The miniaudio library loads the audio buffer and optionally outputs it via the sound card. The playback volume can be adjusted from 0.0 to -60.0 dBFS using the `-g` parameter. This allows the volume to be adapted to the specific board.
* **Output to a WAV file:** Also optionally, the audio track can be saved to a WAV file. To do this, the miniaudio library reads the audio buffer, converts the data into the format specified by the parameters, and writes it to the WAV file. This allows the audio track to be archived or played back on other devices.

## Data Protocol

Here I am compiling some information about the various data protocols. They come from documentation, emerged during testing, or were discovered through reverse engineering. I repeatedly came across undocumented quirks and have documented these as well to make life easier for anyone interested.

Here is a brief explanation of the terms used:

* *CHK SUM* - Checksum
* *DATA BLOCK* - Data block containing the payload data
* *END ADR* - End address of the memory area to be written to
* *END SYNC* - Final synchronization after the actual transmission has ended
* *LEAD SYN* - Synchronization at the beginning of the transmission
* *LSb* - Least significant bit
* *MID SYNC* - Inserted block for re-synchronization
* *MSb* - Most significant bit
* *PROG NUM* - Program number
* *START ADR* - Start address of the memory area to be written to
* *T* - Number of full periods (cycles)
* *TERM SIGN* - Termination byte, signal, or character to close a block

### LC-80 (Mikroelektronik Erfurt)

* Bit order: LSb first
* Byte order: Little Endian
* Checksum: 8-bit modulo 256 (Checksum = sum(n bytes) modulo 256)
* Checksum coverage: The checksum covers only all data bytes in the data block, excluding the header data.
* Special feature: The transmitted address `END ADR` must be one higher than the determined end address of the HEX file (`END_ADR = HEX_END_ADR + 1`)
* RAM start address: 0x2000

Bit encoding:

* Audio signal bit **logic 0**: 2 kHz 12 cycles followed by 1 kHz 3 cycles
* Audio signal bit **logic 1**: 2 kHz 6 cycles followed by 1 kHz 6 cycles

Data record structure:

```text

| LEAD SYNC | PROG NUM | START ADR | END ADR | CHK SUM | MID SYNC   | DATA BLOCK | END SYNC  |
| 1 kHz 4 s | 2 Bytes  |  2 Bytes  | 2 Bytes | 1 Byte  | 2 kHz 2 s  |            | 2 kHz 2 s |
```

### KIM-1 (MOS Technology)

* Bit order: LSb first
* Byte order: Little Endian
* Checksum: 16-bit modulo 65536 (Checksum = sum(n bytes) modulo 65536)
* Checksum coverage: The checksum covers the start address and all data bytes in the data block.
* Special feature: During transmission, no raw bytes are sent; instead, the equivalents of the hex values are sent as ASCII characters. For a byte value of 0x2F in memory, an ASCII character '2' followed by 'F' is sent.

Bit encoding:

* Audio signal bit **logic 0**: 4.968 ms (approx. 3623.188 Hz) 18 cycles followed by 2.484 ms (approx. 22415.459 Hz) 6 cycles
* Audio signal bit **logic 1**: 2.484 ms (approx. 3623.188 Hz) 9 cycles followed by 4.968 ms (approx. 2415.459 Hz) 12 cycles

Data record structure:

```text

| LEAD SYNC  | TERM SIGN | PROG NUM  | DATA BLOCK | TERM SIGN | CHK SUM  | TERM SIGN  |
| 100x 'SYN' |   1x '*'  | 2 SIGNS   |            |   1x '/'  | 2 SIGNS  |  2x 'EOT'  |
```

### Profi-5E (Kammerer)

* Bit order: LSb first
* Byte order: Little Endian
* Checksum: 8-bit modulo 256 (Checksum = sum(n bytes) modulo 256)
* Byte parity bit: 1 = even number of bits
* Checksum coverage: The checksum covers only all data bytes in the data block, excluding the header data.
* Special feature: The transmitted address `END ADR` must be one higher than the determined end address of the HEX file (`END_ADR = HEX_END_ADR + 1`)
* RAM start address: 0x8000

Bit encoding:

* Audio signal bit **logic 0**: 3 kHz 6 cycles
* Audio signal bit **logic 1**: 2 kHz 4 cycles

Data record structure:

```text

| LEAD SYNC | PROG NUM | TERM SIGN |  MID SYNC   | START ADR | END ADR | DATA BLOCK | TERM SIGN |  END SYNC   |
| 1 kHz 7 s | 2 Bytes  | 3 kHz 4 T | 2 kHz 2.7 s |  2 Bytes  | 2 Bytes |            | 3 kHz 4 T | 2 kHz 2.3 s |
```

Bit frame structure using 0x81 as an example:

```text

|   PRE    | LSb |   |   |   |   |   |   | MSb | PARITY |   POST   |   POST   |
| always 0 |  1  | 0 | 0 | 0 | 0 | 0 | 0 |  1  |    1   | always 1 | always 1 |
```

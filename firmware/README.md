# BODY firmware — Rev.5

[Arduino sketch](baronduino_body_rev5/baronduino_body_rev5.ino) for CH552G.

## Build and upload

For PC migration or returning to this task after a break, use the [Windows BODY firmware update guide / Windows書き込み・更新手順](BODY_FW_Update_Windows.md). It covers blank-chip enumeration, Zadig, firmware-specific settings, normal updates, BT1 recovery, and the archived SDCC wrapper workaround.

1. Install Arduino IDE and the [CH55xduino core](https://github.com/DeqingSun/ch55xduino) using its documented installation instructions.
2. Open the Rev.5 sketch. Select CH552 Board, 24 MHz, USB Settings: Default CDC.
3. Compile and upload using the CH55xduino USB bootloader procedure. A blank CH552G enters its ROM bootloader; for recovery, short the BODY BT1 boot pads while plugging in USB.
4. Reconnect and select the CDC serial port. HEAD uploads use serialupdi (8E2); serial monitoring uses 8N1.

## Validation status

The exact core version used for Rev.4 prototype testing has not been recorded here. Rev.4 was tested on prototype BODY hardware with HEAD A8; Rev.5 changes comments only.

On December 9, 2026, an assembled Elecrow-manufactured Rev.A4 board passed BODY firmware upload, Blink upload to HEAD, bidirectional serial communication (confirming the TXin/RXout routing correction), HEAD absence detection/status indication, and HEAD programming through J2. These checks used unpublished firmware Rev.7 (1209:BA20) and an existing HEAD board; the HEAD Rev.A11 five-board sheet was not included.

The Rev.5 firmware published here (1209:C550) has not been tested on the manufactured Rev.A4 board. Rev.7 is planned for publication after dedicated PID approval and merge at pid.codes. The build settings above apply to Rev.5.

Original sketch: [MIT](../LICENSE-FIRMWARE), Copyright (c) 2026 Takashi Yamamoto. CH55xduino is an external dependency. Only the locally modified SDCC wrapper is archived under [tools/ch55xduino-windows](tools/ch55xduino-windows/) with its source, provenance and LGPL-2.1 license; the rest of the core/toolchain is not bundled. Applicable third-party licenses remain in effect. Consult the upstream repository for notices and source. Development VID/PID is the shared 1209:C550; dedicated PID pending.

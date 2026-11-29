# BODY firmware — Rev.5

[Arduino sketch](baronduino_body_rev5/baronduino_body_rev5.ino) for CH552G.

## Build and upload

1. Install Arduino IDE and the [CH55xduino core](https://github.com/DeqingSun/ch55xduino) using its documented installation instructions.
2. Open the Rev.5 sketch. Select CH552 Board, 24 MHz, USB Settings: Default CDC.
3. Compile and upload using the CH55xduino USB bootloader procedure. A blank CH552G enters its ROM bootloader; for recovery, short the BODY BT1 boot pads while plugging in USB.
4. Reconnect and select the CDC serial port. HEAD uploads use serialupdi (8E2); serial monitoring uses 8N1.

The exact core version used for prototype testing has not been recorded here. Rev.4 was tested on prototype hardware; Rev.5 changes comments only. The Rev.A4 circuit and core functions have been validated on electrically equivalent prototype hardware, as confirmed by the developer. The final Rev.A4 PCB has not yet been manufactured or tested.

Original sketch: [MIT](../LICENSE-FIRMWARE), Copyright (c) 2026 Takashi Yamamoto. CH55xduino is an external dependency, not bundled here; its LGPL-2.1 and applicable third-party licenses remain in effect. Consult the upstream repository for notices and source. Development VID/PID is the shared 1209:C550; dedicated PID pending.

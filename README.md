# BARONDUINO EVERY BODY

**USB-C / SerialUPDI / USB serial interface for BARONDUINO EVERY**

HEADの開発・書き込み・シリアル通信を担当するBODYの公式公開リポジトリです。

This repository is dedicated to the BODY development interface. See the [BARONDUINO EVERY project](https://github.com/ymmtynk/BARONDUINO_EVERY) for HEAD and Arduino board definitions.

## Features / 機能

- CH552G USB CDC interface
- SerialUPDI: 115200 bps, 8E2 (PROG LED)
- Serial monitor: 8N1 (MON LED)
- HEAD detection and status indication
- Opening and closing the port at 1200 bps triggers the BODY's own bootloader for firmware updates. Do not use a 1200 bps touch for HEAD uploads.

## Development status / 開発状況

Prototype BODY and HEAD A8 have successfully completed Arduino IDE uploads and automatic serial monitor recovery. Rev.A4 hardware and release firmware are in preparation; design sources and firmware are not yet published. Rev.A3 manufacturing files will not be released.

USB VID/PID currently used for development: 1209:C550 (shared ch55xduino PID). A dedicated PID is planned; it has not yet been assigned.

## Source and licenses / 公開対象

| Item | Location | License |
|---|---|---|
| BODY hardware (Rev.A4) | [hardware/](hardware/) | [CERN-OHL-P-2.0](LICENSE-HARDWARE) |
| Original BODY firmware | [firmware/](firmware/) | [MIT](LICENSE-FIRMWARE) |

Third-party components retain their respective licenses. HEAD manufacturing data remains outside the scope of this repository.

Arduino is a trademark of Arduino S.r.l. This independent project is not affiliated with or endorsed by Arduino.

Copyright (c) 2026 Takashi Yamamoto.

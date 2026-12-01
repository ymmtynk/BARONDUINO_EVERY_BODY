# BARONDUINO EVERY BODY

**USB-C / SerialUPDI / USB serial interface for BARONDUINO EVERY**

HEADの開発・書き込み・シリアル通信を担当するBODYの公式公開リポジトリです。

See the [BARONDUINO EVERY project](https://github.com/ymmtynk/BARONDUINO_EVERY) for HEAD and Arduino board definitions.

| Top / 表面 | Bottom / 裏面 |
| :---: | :---: |
| <img src="hardware/images/BARONDUINO_EVERY_BODY_RevA4_top.png" alt="BODY Rev.A4 top" width="400"> | <img src="hardware/images/BARONDUINO_EVERY_BODY_RevA4_bottom.png" alt="BODY Rev.A4 bottom" width="400"> |

Rev.A4 corrects the HEAD UART routing. The five pogo pins connect to the HEAD before embedding. J2 provides access to UPDI and UART for an embedded HEAD with accessible debug terminals. [Hardware details and design files](hardware/)

## Features / 機能

- CH552G USB CDC interface
- SerialUPDI: 115200 bps, 8E2 (PROG LED)
- Serial monitor: 8N1 (MON LED)
- Automatic return to MON hardware mode after 1 s without host traffic
- HEAD detection and status indication
- 1200 bps touch triggers the BODY bootloader; do not use it for HEAD uploads.

## Development status / 開発状況

Rev.A4 editable hardware design and firmware Rev.5 are published. Prototype BODY with HEAD A8 and firmware Rev.4 were tested for Arduino IDE upload and automatic serial monitor recovery. Rev.5 changes comments only; executable source is unchanged. The Rev.A4 circuit and core functions have been validated on electrically equivalent prototype hardware, as confirmed by the developer. The final Rev.A4 PCB has not yet been manufactured or tested. Rev.A3 manufacturing files are not released.

USB development VID/PID: 1209:C550 (shared ch55xduino PID). Dedicated PID not yet assigned.

## Source and licenses / 公開対象

| Item | Location | License |
|---|---|---|
| BODY hardware Rev.A4 | [hardware](hardware/) | [CERN-OHL-P-2.0](LICENSE-HARDWARE) |
| Original BODY firmware Rev.5 | [firmware](firmware/) | [MIT](LICENSE-FIRMWARE) |

Third-party components retain their respective licenses. HEAD manufacturing data is outside this repository.

Arduino is a trademark of Arduino S.r.l. This independent project is not affiliated with or endorsed by Arduino.

Copyright (c) 2026 Takashi Yamamoto.

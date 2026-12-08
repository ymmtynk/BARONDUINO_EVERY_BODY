# BARONDUINO Every BODY

[日本語](README.md) · [BARONDUINO Every](https://github.com/ymmtynk/BARONDUINO_EVERY/blob/main/README.en.md) · [Getting Started](https://baronduino.uk/en/every/start/)

BODY is the CH552G-based USB-C programming and serial interface for BARONDUINO Every HEAD. It uses SerialUPDI at 115200 baud (8E2) for programming. Serial monitoring uses 8N1. See the [English Q&A](https://baronduino.uk/en/every/faq/) for uploading, serial monitoring and indicators.

## Rev.A4 hardware

The board measures 31 × 28 × 1.6 mm. With the pedestal fitted, the assembled height is approximately 8 mm as a design estimate, excluding protrusions and mounting spacers.

- [Editable hardware design and manufacturing files](hardware/)
- [Pedestal STEP file](hardware/pedestal/BARONDUINO_Every_BODY_RevA4_pedestal.step)
- [Published firmware and build instructions](firmware/)
- [Windows BODY firmware update and recovery guide (Japanese)](firmware/BODY_FW_Update_Windows.md)

| BODY J2 | Signal | HEAD debug port |
| --- | --- | --- |
| 1 | GND | GND |
| 2 | UPDI | UPDI |
| 3 | RXout | RX |
| 4 | TXin | TX |

For an externally powered HEAD, remove the 5V EN jumper at pins 6–7 and leave BODY’s 5 V line disconnected. Disconnect BODY from HEAD before switching off the external supply. Keep an externally powered HEAD out of BODY’s pogo-pin pedestal.

## Status and licenses

The public firmware in this repository is Rev.5 (1209:C550). On December 9, 2026, an Elecrow-manufactured Rev.A4 board was assembled and tested using unpublished firmware Rev.7 (1209:BA20). The following checks passed:

- Blank CH552G ROM bootloader enumeration and BODY firmware upload
- Blink sketch upload to HEAD
- Bidirectional serial communication (HEAD to PC and PC to HEAD), confirming the TXin/RXout routing correction from Rev.A3
- HEAD absence detection and status indication
- HEAD programming through J2

Testing used an existing HEAD board; the HEAD Rev.A11 five-board sheet was not included in this test. Rev.7 is planned for publication after dedicated PID approval and merge at pid.codes. Rev.5 has not been tested on the manufactured Rev.A4 board. Rev.4 was tested on prototype BODY hardware with HEAD A8; Rev.5 changes comments only.

- Rev.A4 hardware design: [CERN-OHL-P-2.0](LICENSE-HARDWARE)
- Original BODY firmware: [MIT](LICENSE-FIRMWARE). Third-party components retain their respective licenses.

Arduino is a trademark of Arduino S.r.l.

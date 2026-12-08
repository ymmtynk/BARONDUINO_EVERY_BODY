# BODY hardware — Rev.A4

31 × 28 mm, two-layer CH552G USB-C carrier and SerialUPDI programmer.

- [Editable KiCad 8 project](kicad/BARONDUINO_Every_BODY_RevA4.kicad_pro), [schematic](kicad/BARONDUINO_Every_BODY_RevA4.kicad_sch), [PCB](kicad/BARONDUINO_Every_BODY_RevA4.kicad_pcb)
- [Gerber and drill files](gerber/), [ZIP](docs/BARONDUINO_Every_BODY_RevA4_gerber.zip)
- [Schematic PDF](docs/BARONDUINO_Every_BODY_RevA4_schematic.pdf), [BOM](docs/BARONDUINO_Every_BODY_RevA4_BOM.csv), [pick and place](docs/BARONDUINO_Every_BODY_RevA4_PickAndPlace.csv)
- [Fabrication notes](docs/README_fab.txt), [additional checks](docs/drc_extra.txt)
- [Pedestal STEP](pedestal/BARONDUINO_Every_BODY_RevA4_pedestal.step)

![BODY assembled](https://raw.githubusercontent.com/ymmtynk/BARONDUINO.uk/main/assets/product/body_ped_t_s.png)

![HEAD mounted](https://raw.githubusercontent.com/ymmtynk/BARONDUINO.uk/main/assets/product/body_ped_head_t_s.png)


Rev.A4 corrects the HEAD UART routing: P3.2 TX via R13 to RXout; P3.4 RX via R11 from TXin. J1 shell legs are connected by the connector itself; three unconnected shell pads in DRC are intentional.

KiCad 10 editing, schematic-to-PCB update and Gerber export were tested during development.

On December 9, 2026, an Elecrow-manufactured Rev.A4 PCB was assembled and tested using unpublished BODY firmware Rev.7 (1209:BA20). ROM bootloader enumeration, BODY firmware upload, Blink upload to HEAD, bidirectional HEAD–PC serial communication, HEAD absence detection/status indication, and HEAD programming through J2 passed. Bidirectional serial testing confirmed the TXin/RXout routing correction from Rev.A3.

Testing used an existing HEAD board, not the HEAD Rev.A11 five-board sheet. The public Rev.5 firmware (1209:C550) has not been tested on this Rev.A4 board. Rev.7 is planned for publication after dedicated PID approval and merge at pid.codes. Review fabrication notes and Gerbers before ordering.

Copyright (c) 2026 Takashi Yamamoto. [CERN-OHL-P-2.0](../LICENSE-HARDWARE).

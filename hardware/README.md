# BODY hardware — Rev.A4

31 × 28 mm, two-layer CH552G USB-C carrier and SerialUPDI programmer.

- [Editable KiCad 8 project](kicad/BARONDUINO_EVERY_BODY_RevA4.kicad_pro), [schematic](kicad/BARONDUINO_EVERY_BODY_RevA4.kicad_sch), [PCB](kicad/BARONDUINO_EVERY_BODY_RevA4.kicad_pcb)
- [Gerber and drill files](gerber/), [ZIP](docs/BARONDUINO_EVERY_BODY_RevA4_gerber.zip)
- [Schematic PDF](docs/BARONDUINO_EVERY_BODY_RevA4_schematic.pdf), [BOM](docs/BARONDUINO_EVERY_BODY_RevA4_BOM.csv), [pick and place](docs/BARONDUINO_EVERY_BODY_RevA4_PickAndPlace.csv)
- [Fabrication notes](docs/README_fab.txt), [additional checks](docs/drc_extra.txt)
- [Pedestal STEP](pedestal/BARONDUINO_EVERY_BODY_RevA4_pedestal.step)

![BODY assembled](https://raw.githubusercontent.com/ymmtynk/BARONDUINO.uk/main/assets/product/body_ped_t_s.png)

![HEAD mounted](https://raw.githubusercontent.com/ymmtynk/BARONDUINO.uk/main/assets/product/body_ped_head_t_s.png)

製造用基板図：[表面](images/BARONDUINO_EVERY_BODY_RevA4_top.png) / [裏面](images/BARONDUINO_EVERY_BODY_RevA4_bottom.png)

Rev.A4 corrects the HEAD UART routing: P3.2 TX via R13 to RXout; P3.4 RX via R11 from TXin. J1 shell legs are connected by the connector itself; three unconnected shell pads in DRC are intentional.

KiCad 10 editing, schematic-to-PCB update and Gerber export were tested during development. The Rev.A4 circuit and core functions have been validated on electrically equivalent prototype hardware, as confirmed by the developer. The final Rev.A4 PCB has not yet been manufactured or tested. Review fabrication notes and Gerbers before ordering.

Copyright (c) 2026 Takashi Yamamoto. [CERN-OHL-P-2.0](../LICENSE-HARDWARE).

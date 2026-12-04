BARONDUINO Every/BODY (carrier / SerialUPDI programmer, CH552G)  Rev.A4
2026-12-04 (same Rev.A4, silk only): board name spelled "BARONDUINO Every/BODY" (was "EVERY/BODY"); only F_SilkS changed, all other layers byte-identical.
Please check in a Gerber viewer before ordering.

Board      : 31.00 x 28.00 mm, corners R2.5, 2 layers, FR-4 1.6 mm, 1 oz, green solder mask, white silk
             (a 0.8 mm version is planned for the business card; this set is the 1.6 mm stand-alone board)
Rules      : signal 0.25 mm, power 0.40 mm, min clearance 0.20 mm (only the J1 USB-C pin lands keep their 0.15 mm pad-to-pad gap: fixed 0.85 mm pin pitch), 45 deg bends only
Vias       : 0.35 mm drill / 0.70 mm pad, tented; 18 vias.
Holes      : PTH file  - 0.35 vias, 0.40 USB-C pins, 0.60 USB-C shell slots (G85), 0.65 BT1 (1.27 mm), 1.00 pogo pins and J2
             NPTH file - 4 x dia 2.1 (M2) at 2.5 mm from the corners; the pedestal is fixed through these holes
Sides      : TOP = SMD side (all SMD parts, all solder joints).
             BOTTOM = pedestal side: the head sits in the pedestal over the pogo row; J1 body and the pogo pins are on the bottom,
             soldered on the top. Head outline (x 15.52-25.68, y 1.30-26.70) on the bottom silk.
Head pins  : P1..P5 low-cost DIP pogo pins (hole 1.0, land 1.85) in a vertical row at X 20.6, 5V end up:
             P1 +5V (y 21.62), P2 RXout (19.08), P3 TXin (16.54), P4 GND (14.00, thermal relief), P5 UPDI (11.46).
LEDs       : 1005 LEDs at the bottom edge of the top (light on the desk) and seen through the board from the back:
             four LED windows on the bottom (x 5.05-6.95 / 7.55-9.45 / 10.25-12.15 / 12.75-14.50, y 0.40-1.40) with NO copper and
             NO solder mask; the LED names (PWR / MON / PROG / HEAD) are printed IN the windows (on bare laminate) - intended.
             TOP: one solder-mask opening per LED over both pads and the gap between them (x 5.17-6.83 / 7.67-9.33 / 10.37-12.03 /
             12.87-14.53, y 0.53-1.27; no copper between the pads) so the light reaches the laminate - intended (no mask dam there).
             GND partitions (0.3 mm) between the windows. Colours: DL1 PWR green, DL2 MON blue, DL3 PROG orange, DL4 HEAD red.
Bottom     : GND pour (one piece, J1 GND pins on thermal reliefs), no pour within dia 5.0 of each M2 hole and in the LED windows.
             Bottom copper besides the pour: USB D+ (J1 -> D1 / U1, and on to R4), CC2 hop, the VBUS link between the J1 VBUS pin
             groups, RXD1_ hop, TXin (P3 -> J2-4), RXout (via from R13 -> J2-3), GND partitions, relief spokes of J1 / J2 / P4.
J1 shell   : the 4 shell legs (slots) are NOT linked by copper on the board: the connector shell is one metal piece.
             Only one leg goes on (top) to C1 4n7 / R1 1M -> GND. A Gerber net check therefore sees the shell net in 4 pieces - intended.
J2         : 1x7 2.54 mm header at the right edge, from the bottom: 1 GND (square), 2 UPDI, 3 RXout, 4 TXin, 5 +5V_HDR, 6 +5V_HDR, 7 +5V.
             A short pin on 6-7 puts +5V on pin 5 (5V EN). Labels on both sides (bottom: between the pads and the edge, readable from the edge).
Assembly   : SMD on top (1005, 1608 C2, 1206, SOD-323, SOT-143, SOP-16); through hole: J1 USB4085-GF-A (from the bottom), P1..P5 pogo pins (bottom).
             DNP (not fitted): J2 (user fits a straight or right-angle 1x7 header), BT1 (BOOT, 1.27 mm: short the two holes at plug-in
             to recover the ROM bootloader). TP1 / TP2 of Rev.A2 are removed.
             U1 (CH552G) is programmed over USB after assembly (a blank chip starts in the ROM bootloader).
P&P        : rotations in the IPC-7351 zero orientation (pin 1 upper left; LED / diode: cathode = pin 1 on the left):
             U1 180 deg (pin 1 lower right, silk triangle), DL1-DL4 0 deg (cathode = GND pad on the left, silk bar), D1 90, D2 180.
Silk       : top: designators 0.6 mm (R6 / R13 / D1 0.55), polarity marks, U1 pin 1 triangle, D1 pin 1 dot, J2 box / labels / pins 6-7 block,
             dia 4 circles round the M2 holes, board name and REV.A4 at the top, wine-glass-and-rose mark at the bottom right.
             bottom: J1 outline, head outline, function names at the pogo pins (5V / RX out / TX in / GND / UPDI), J2 box / labels / pins 6-7 block, BOOT box, LED names in the LED windows,
             repository QR (x 6.34-14.26, y 19.44-27.36: 33 x 33 modules of 0.24 mm, light modules = silk) and the licence text
             beside J1 (CERN-OHL-P-2.0 / (c) 2026 / Takashi Yamamoto, 1.0 mm, same direction as the QR). The QR, the licence
             text and the I of UPDI are printed over tented vias - intended.
Circuit    : Rev.A4 corrects the head UART of Rev.A3 (TXin / RXout were on the CH552 TX / RX pins the wrong way round):
             R13 (from P3.2 TX) -> RXout (P2, J2-3), R11 (from P3.4 RX) -> TXin (P3, J2-4). No other change; numbering as Rev.A2.
Files      : F_Cu .gtl / B_Cu .gbl / F_Mask .gts / B_Mask .gbs / F_SilkS .gto / B_SilkS .gbo / F_Paste .gtp / Edge_Cuts .gm1 / PTH .drl / NPTH .drl (metric)
Self-check : drc_extra.txt = Gerber read-back check (copper DRC, 45 deg, paste, mask, silk, drill; the 4 bottom LED windows are accepted
             as intended pad-less mask openings and the LED names in them as intended silk) + extra checks (clearance with coordinates,
             NPTH, part spacing, pads touching, head J2 tails).
Open point : confirm with Elecrow that silk printed in the mask-free LED windows is not clipped, and that the QR silk
             (0.24 mm modules / gaps) is printed without merging.

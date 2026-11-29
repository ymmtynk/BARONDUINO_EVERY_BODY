// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Takashi Yamamoto
// BARONDUINO EVERY/BODY firmware (CH552G)  -- stage 3: mode switch by line coding (rev 2)
// rev 2: P3.4 head RX with pull-up; target->host bytes dropped while the port is closed
// rev 3: faster PROG mode - target replies are batched into one USB packet (flush after
//        the UART has been idle for ~3 frames), UART1 RX drained while transmitting
// rev 4: PROG mode falls back to the MON hardware setup after 1 s without host traffic
//        (avrdude finished); the next host byte with 8E2 still set re-enters PROG mode
// rev 5: comments only - head UART signal names follow the Rev.A4 board (P3.2 TX -> RXout,
//        P3.4 RX <- TXin); no code change
// Board: CH55xduino "CH552 Board", USB Settings: Default CDC, 24 MHz
//
// Mode is chosen from the host's line coding (Rev.A4 schematic note 2):
//   parity EVEN (avrdude -c serialupdi opens 8E2) -> PROG mode: UART1 on P1.6/P1.7 (UPDI side)
//   anything else (Serial Monitor, 8N1)            -> MON  mode: UART1 on P3.2/P3.4 (head RX/TX)
// In PROG mode a baud rate below the UART1 hardware minimum (~5.9 kbaud, e.g. avrdude's
// 300 baud "double break") is bit-banged on P1.7 and echoed back to the host.
//
// Pins (ch55xduino numbering = port*10 + bit)
//   14 P1.4 HEAD LED  (blinks when no head is detected, MON mode only)
//   15 P1.5 PROG LED  (on in PROG mode)
//   31 P3.1 MON  LED  (on in MON mode while the port is open)
//   16 P1.6 RXD1  UPDI side, direct      17 P1.7 TXD1  UPDI side, via R5 4k7
//   32 P3.2 TXD1_ -> RXout (R13) -> head RX     34 P3.4 RXD1_ <- TXin (R11) <- head TX
//   30 P3.0 HEAD_DET: reads the UPDI line through R12 (R6 pull-down; head pulls it up)

#define LED_HEAD 14
#define LED_PROG 15
#define LED_MON  31
#define PIN_UPDI_RX 16
#define PIN_UPDI_TX 17
#define PIN_HEAD_TX 32
#define PIN_HEAD_RX 34
#define PIN_HEAD_DET 30

#define SCON1_TB8 0x08          // U1TB8: 9th bit (parity) to transmit

extern __xdata uint8_t LineCoding[];          // from USBCDC.c: baud(4, LE), stop, parity, data bits
extern volatile __xdata uint8_t controlLineState;

#define MODE_NONE 0
#define MODE_MON  1
#define MODE_PROG 2

__xdata uint8_t lc[7];          // last applied line coding
__xdata uint8_t mode = MODE_NONE;
__xdata uint8_t slowBaud = 0;   // 1: bit-bang (baud below UART1 range)
__xdata uint16_t bitUs = 9;     // one bit time in us
__xdata uint32_t lastBlink = 0;
__xdata uint8_t blink = 0;
__xdata uint8_t headPresent = 0;
__xdata uint8_t usbPending = 0;      // bytes written to USB but not flushed yet
__xdata uint32_t lastRxUs = 0;       // time of the last byte received from UART1
__xdata uint16_t idleUs = 300;       // flush after this much UART silence
__xdata uint32_t lastHostMs = 0;     // last time the host sent us a byte
#define PROG_TIMEOUT_MS 1000

static uint8_t evenParity(uint8_t b) {   // returns the parity bit that makes the count of 1s even
  b ^= b >> 4; b ^= b >> 2; b ^= b >> 1;
  return b & 1;
}

static uint32_t lcBaud(void) {
  return (uint32_t)lc[0] | ((uint32_t)lc[1] << 8) | ((uint32_t)lc[2] << 16) | ((uint32_t)lc[3] << 24);
}

static void setUart1Baud(uint32_t baud) {      // U1SMOD=1: baud = Fsys / 16 / (256 - SBAUD1)
  uint32_t div = (F_CPU / 16 + baud / 2) / baud;
  if (div < 1) div = 1;
  if (div > 256) div = 256;
  SBAUD1 = (uint8_t)(256 - div);
}

static void setHwMode(uint8_t newMode);

static void applyLineCoding(void) {
  for (uint8_t i = 0; i < 7; i++) lc[i] = LineCoding[i];
  uint32_t baud = lcBaud();
  if (baud == 0) baud = 115200;
  bitUs = (uint16_t)((1000000UL + baud / 2) / baud);
  // MON: ~3 frames of silence. PROG: the UPDI target answers only after its guard time
  // (128 idle bits by default), so wait a little longer than that before flushing, to
  // send the echo and the reply in one USB packet.
  {
    uint32_t t = (uint32_t)bitUs * ((lc[5] == 2) ? 150 : 33);
    idleUs = (t > 60000UL) ? 60000U : (uint16_t)t;
  }
  slowBaud = (baud < (F_CPU / 16 / 256 + 1)) ? 1 : 0;

  setHwMode((lc[5] == 2) ? MODE_PROG : MODE_MON);   // parity 2 = even
}

// pin/UART setup for one mode, using the line coding already in lc[]
static void setHwMode(uint8_t newMode) {
  uint32_t baud = lcBaud();
  if (baud == 0) baud = 115200;
  Serial1_flush();

  if (newMode == MODE_PROG) {
    // P3.2 (RXout to the head RX): UART1 leaves P3, keep it idle high by GPIO
    pinMode(PIN_HEAD_TX, OUTPUT);
    digitalWrite(PIN_HEAD_TX, HIGH);
    pinMode(PIN_HEAD_RX, INPUT_PULLUP);
    if (slowBaud) {
      // UART1 parks on P3 (idle high), P1.7 becomes a plain GPIO for bit-banging
      PIN_FUNC |= bUART1_PIN_X;
      pinMode(PIN_UPDI_TX, OUTPUT);
      digitalWrite(PIN_UPDI_TX, HIGH);
    } else {
      pinMode(PIN_UPDI_TX, OUTPUT);           // TXD1 via R5 4k7
      digitalWrite(PIN_UPDI_TX, HIGH);
      PIN_FUNC &= ~bUART1_PIN_X;              // UART1 -> P1.6 / P1.7
      setUart1Baud(baud);
      U1SM0 = 1;                              // 9-bit mode: 8 data + parity
    }
    pinMode(PIN_UPDI_RX, INPUT);
    digitalWrite(LED_PROG, HIGH);
    digitalWrite(LED_MON, LOW);
  } else {
    pinMode(PIN_UPDI_TX, INPUT);              // release the UPDI line (Hi-Z)
    pinMode(PIN_UPDI_RX, INPUT);
    pinMode(PIN_HEAD_RX, INPUT_PULLUP);       // idle high when no head (avoids noise bytes)
    pinMode(PIN_HEAD_TX, OUTPUT);
    digitalWrite(PIN_HEAD_TX, HIGH);
    PIN_FUNC |= bUART1_PIN_X;                 // UART1 -> P3.2 / P3.4
    if (!slowBaud) setUart1Baud(baud);
    U1SM0 = 0;                                // 8-bit mode (8N1)
    digitalWrite(LED_PROG, LOW);
  }
  // drop anything received during the switch
  while (Serial1_available()) Serial1_read();
  mode = newMode;
}

static uint8_t lineCodingChanged(void) {
  for (uint8_t i = 0; i < 7; i++)
    if (lc[i] != LineCoding[i]) return 1;
  return 0;
}

// one frame bit-banged on P1.7 with the current line coding (used for avrdude's 300-baud break)
static void bitBangFrame(uint8_t b) {
  uint8_t parity = lc[5];          // 0 none, 1 odd, 2 even
  uint8_t stops = (lc[4] == 2) ? 2 : 1;
  digitalWrite(PIN_UPDI_TX, LOW);  // start bit
  delayMicroseconds(bitUs);
  uint8_t ones = 0;
  for (uint8_t i = 0; i < 8; i++) {
    uint8_t v = (b >> i) & 1;
    ones += v;
    digitalWrite(PIN_UPDI_TX, v);
    delayMicroseconds(bitUs);
  }
  if (parity == 2 || parity == 1) {
    uint8_t p = ones & 1;            // even parity bit
    if (parity == 1) p ^= 1;
    digitalWrite(PIN_UPDI_TX, p);
    delayMicroseconds(bitUs);
  }
  digitalWrite(PIN_UPDI_TX, HIGH);   // stop bit(s)
  for (uint8_t s = 0; s < stops; s++) delayMicroseconds(bitUs);
}

// move everything UART1 has received into the USB IN buffer (no flush here)
static void drainRx(void) {
  uint8_t hostReading = (controlLineState & 0x01) || (mode == MODE_PROG);
  while (Serial1_available()) {
    uint8_t d = Serial1_read();
    if (hostReading) { USBSerial_write(d); usbPending = 1; }
    lastRxUs = micros();
  }
}

void setup() {
  pinMode(LED_HEAD, OUTPUT); digitalWrite(LED_HEAD, LOW);
  pinMode(LED_PROG, OUTPUT); digitalWrite(LED_PROG, LOW);
  pinMode(LED_MON,  OUTPUT); digitalWrite(LED_MON,  LOW);
  pinMode(PIN_HEAD_DET, INPUT);
  Serial1_begin(115200);            // enables UART1 + its interrupt; reconfigured below
  applyLineCoding();
}

void loop() {
  uint32_t now = millis();

  if (lineCodingChanged()) { applyLineCoding(); lastHostMs = now; }

  // USBSerial_write() only sends while controlLineState != 0. Some hosts open the port
  // for avrdude without asserting DTR/RTS; in PROG mode the port is open by definition
  // (the host has just set 8E2), so mark it open via the RTS bit (bit 1). The 1200-baud
  // bootloader trigger in USBCDC.c only looks at DTR (bit 0), so it is not affected.
  if (mode == MODE_PROG && controlLineState == 0) controlLineState = 0x02;

  // ---- host -> target
  while (USBSerial_available()) {
    if (lineCodingChanged()) applyLineCoding();
    uint8_t c = USBSerial_read();
    lastHostMs = now;
    if (mode != MODE_PROG && lc[5] == 2) setHwMode(MODE_PROG);   // avrdude is back
    if (mode == MODE_PROG) {
      if (slowBaud) {
        bitBangFrame(c);
        USBSerial_write(c);          // echo, as the UPDI line would
        USBSerial_flush();
      } else {
        if (evenParity(c)) SCON1 |= SCON1_TB8; else SCON1 &= ~SCON1_TB8;
        Serial1_write(c);
        Serial1_flush();
        delayMicroseconds(bitUs);    // second stop bit (8E2)
        drainRx();                   // keep the 16-byte UART1 RX buffer from overflowing
      }
    } else {
      Serial1_write(c);
      drainRx();
    }
  }

  // ---- target -> host (in PROG mode this includes the echo of our own bytes)
  // Batch: collect bytes and send one USB packet once the UART has been quiet for
  // ~3 frames, so an echo and the target's reply travel in the same USB packet.
  drainRx();
  if (usbPending && (uint32_t)(micros() - lastRxUs) >= idleUs) {
    USBSerial_flush();
    usbPending = 0;
  }

  // ---- PROG timeout: avrdude has finished -> release the UPDI line, back to MON setup
  if (mode == MODE_PROG && (uint32_t)(now - lastHostMs) >= PROG_TIMEOUT_MS) {
    if (usbPending) { USBSerial_flush(); usbPending = 0; }
    setHwMode(MODE_MON);
    if (controlLineState == 0x02) controlLineState = 0;   // undo the PROG-mode RTS mark
  }

  // ---- LEDs and head detection
  uint8_t portOpen = controlLineState & 0x01;
  if (mode == MODE_MON) {
    headPresent = digitalRead(PIN_HEAD_DET);
    digitalWrite(LED_MON, portOpen ? HIGH : LOW);
    if (headPresent) {
      digitalWrite(LED_HEAD, LOW);
    } else if (now - lastBlink >= 250) {
      lastBlink = now;
      blink ^= 1;
      digitalWrite(LED_HEAD, blink);
    }
  }
}

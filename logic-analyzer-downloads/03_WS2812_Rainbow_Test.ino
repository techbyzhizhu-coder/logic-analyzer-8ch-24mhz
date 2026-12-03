/*
 * OpenS3-CAM GPIO48 RGB signal capture demonstration.
 * Connect analyzer GND to R20 / GND first; CH0 to R15 / GPIO48.
 * Capture at 8 or 12 MS/s and measure the actual high/low intervals.
 * This software-toggle example is NOT a timing-accurate WS2812 driver.
 * digitalWrite overhead and interrupts affect pulse widths. For reliable
 * LED operation, use a suitable hardware-backed library and validate it
 * against the exact LED datasheet. Decoder support depends on software.
 */

#define RGB_PIN 48

// Software-toggle timing demonstration; attempts green in GRB order.
void sendBit(bool b) {
  if (b) {
    // Demonstration high/low sequence for a one; measure actual timing.
    digitalWrite(RGB_PIN, HIGH);
    delayMicroseconds(1);
    digitalWrite(RGB_PIN, LOW);
  } else {
    // Demonstration high/low sequence for a zero; measure actual timing.
    digitalWrite(RGB_PIN, HIGH);
    digitalWrite(RGB_PIN, LOW);
    delayMicroseconds(1);
  }
}

void setup() {
  pinMode(RGB_PIN, OUTPUT);
  digitalWrite(RGB_PIN, LOW);
  delay(1000);
}

void loop() {
  // Send 24 color bits in GRB order.
  for (int i = 0; i < 8; i++) sendBit(1); // G = 0xFF
  for (int i = 0; i < 8; i++) sendBit(0); // R = 0x00
  for (int i = 0; i < 8; i++) sendBit(0); // B = 0x00
  
  // Hold the output low between frames.
  digitalWrite(RGB_PIN, LOW);
  delay(500);
}

/*
 * OpenS3-CAM UART capture test.
 * Connect analyzer GND to R20 / GND first; CH0 to R01 / TX / GPIO43.
 * Capture: 2 MS/s, CH0 falling edge, UART 115200 baud, 8-N-1.
 * On ESP32-S3, Serial may route to native USB CDC. Check the board
 * settings if output is visible on USB but not on the GPIO43 TX pin.
 */

void setup() {
  // Initialize Serial; the actual USB/UART route depends on board settings.
  Serial.begin(115200);
  delay(1000);
  Serial.println("[SYSTEM INIT] OpenS3-CAM UART Logic Packet Generator Ready.");
}

void loop() {
  // Print the test string once per second.
  Serial.println("OK_TEST");
  
  // Print a status message to Serial.
  Serial.println("-> Packet sent: OK_TEST (Probe on TX Pin)");
  delay(1000);
}

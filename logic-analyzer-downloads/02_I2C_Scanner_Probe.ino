/*
 * OpenS3-CAM I2C address and ACK/NAK capture test.
 * GND -> R20 / GND first; CH0 -> R17 / GPIO21 / SDA;
 * CH1 -> R16 / GPIO47 / SCL. Verify your actual board configuration.
 * Capture: 4 MS/s; I2C SDA=CH0, SCL=CH1; seven-bit address display.
 * Suitable pull-ups to the target logic supply are required.
 * Despite the filename, this sketch probes one configured address.
 * It writes register pointer 0x75 but does not read WHO_AM_I data.
 * A NAK is expected when no slave is connected; it does not prove
 * that all controller code, timing or wiring is correct.
 */

#include <Wire.h>

#define SDA_PIN 21
#define SCL_PIN 47

// Example seven-bit addresses: MPU6050 0x68, AHT20 0x38, SHT30 0x44, OLED 0x3C.
const uint8_t TARGET_DEVICE_ADDR = 0x68;

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  // Initialize the selected I2C pins.
  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(100000); // 100 kHz test clock; change only if the bus and slave support it.
  
  Serial.println("[SYSTEM INIT] OpenS3-CAM I2C Logic Bus Probe Active.");
  Serial.printf("-> Pinout: SDA=GPIO%d, SCL=GPIO%d, Clock=100kHz\n", SDA_PIN, SCL_PIN);
}

void loop() {
  Serial.printf("\n[PROBE] Sending I2C Start Frame to Address 0x%02X...\n", TARGET_DEVICE_ADDR);
  
  // Write a register pointer byte. No sensor read is performed here.
  Wire.beginTransmission(TARGET_DEVICE_ADDR);
  Wire.write(0x75);
  
  // Request no STOP; a subsequent transfer is needed for a repeated START.
  uint8_t err = Wire.endTransmission(false);

  if (err == 0) {
    Serial.println("-> [RESULT] Slave responded with ACK! (Sensor connected & active)");
  } else {
    Serial.printf("-> [RESULT] Slave NAK (error: %u). No response on bus (Normal if no sensor plugged).\n", err);
  }
  
  delay(1000);
}

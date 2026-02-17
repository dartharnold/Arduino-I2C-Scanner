#include <Arduino.h>
#include <Wire.h> // Include the I2C library

void setup() {
  Wire.begin(); // Initialize I2C as master
  Serial.begin(9600); // Start serial communication
  while (!Serial);    // Wait for Serial Monitor (needed for some boards)

  Serial.println("\nI2C Scanner");
}

void loop() {
  byte error, address;
  int devicesFound = 0;

  Serial.println("Scanning...");

  // Scan all possible I2C addresses (1 to 126)
  for (address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    error = Wire.endTransmission();

    if (error == 0) {
      Serial.print("I2C device found at address 0x");
      if (address < 16) Serial.print("0");
      Serial.print(address, HEX);
      Serial.println("  !");

      devicesFound++;
    }
    else if (error == 4) {
      Serial.print("Unknown error at address 0x");
      if (address < 16) Serial.print("0");
      Serial.println(address, HEX);
    }
  }

  if (devicesFound == 0) {
    Serial.println("No I2C devices found\n");
  } else {
    Serial.println("Scan complete\n");
  }

  delay(2000); // Wait 2 seconds before next scan
}

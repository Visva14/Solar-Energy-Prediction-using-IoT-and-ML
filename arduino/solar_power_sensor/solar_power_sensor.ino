#include <Wire.h>
#include <Adafruit_INA219.h>

Adafruit_INA219 ina219;

void setup() {
  Serial.begin(9600);
  while (!Serial) {
    delay(1); // Wait for serial monitor
  }

  if (!ina219.begin()) {
    Serial.println("Failed to find INA219 chip");
    while (1) {
      delay(10);
    }
  }

  Serial.println("INA219 Found!");
}

void loop() {
  float busVoltage = ina219.getBusVoltage_V();
  float current_mA = ina219.getCurrent_mA();
  float current_A = current_mA / 1000.0; // Convert mA to A
  float power_W = busVoltage * current_A; // Calculate power

  Serial.print("Bus Voltage: ");
  Serial.print(busVoltage);
  Serial.println(" V");

  Serial.print("Current: ");
  Serial.print(current_A);
  Serial.println(" A");

  Serial.print("Power: ");
  Serial.print(power_W);
  Serial.println(" W");

  Serial.println(" "); //Add a blank line for readability.

  delay(1000); // Delay for 1 second
}

// INA219 전류센서모듈 실험 #2 - Standard LCD Version
#include <Wire.h>
#include <INA219_WE.h>
#include <LiquidCrystal.h> // Standard LCD library

#define I2C_ADDRESS 0x40

INA219_WE ina219(I2C_ADDRESS);

// Define LCD pins (adjust these to your wiring)
const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);
const int backlightPin = 7
void setup() {
  Serial.begin(9600);
  Wire.begin();
  lcd.begin(16, 2); // Initialize the LCD (16 characters, 2 lines)
  // lcd.backlight(7);
  lcd.clear();


  if (!ina219.init()) {
    Serial.println("INA219 not connected!");
    lcd.print("INA219");
    lcd.setCursor(0, 1);
    lcd.print("not connected!");
    while (1); // Halt execution if INA219 is not found
  }

  lcd.clear();
  lcd.print("Voltage:");
  lcd.setCursor(0, 1);
  lcd.print("Current:");

  Serial.println("INA219 Current Sensor with solar panel");
}

void loop() {
  float shuntVoltage_mV = 0.0;
  float loadVoltage_V = 0.0;
  float busVoltage_V = 0.0;
  float current_mA = 0.0;
  float power_mW = 0.0;
  bool ina219_overflow = false;

  shuntVoltage_mV = ina219.getShuntVoltage_mV();
  busVoltage_V = ina219.getBusVoltage_V();
  current_mA = ina219.getCurrent_mA();
  power_mW = ina219.getBusPower();
  loadVoltage_V = busVoltage_V + (shuntVoltage_mV / 1000);
  ina219_overflow = ina219.getOverflow();

  Serial.print("Shunt Voltage [mV]: ");
  Serial.println(shuntVoltage_mV);
  Serial.print("Bus Voltage [V]: ");
  Serial.println(busVoltage_V);
  Serial.print("Load Voltage [V]: ");
  Serial.println(loadVoltage_V);
  Serial.print("Current[mA]: ");
  Serial.println(current_mA);
  Serial.print("Bus Power [mW]: ");
  Serial.println(power_mW);

  lcd.setCursor(8, 0);
  lcd.print(loadVoltage_V);
  lcd.print("V       "); // Clear extra characters
  lcd.setCursor(8, 1);
  lcd.print(current_mA);
  lcd.print("mA       "); // Clear extra characters

  if (!ina219_overflow) {
    Serial.println("Values OK - no overflow");
  } else {
    Serial.println("Overflow! Choose higher PGAIN");
  }
  Serial.println();

  delay(1000);
}
#include <Wire.h>
#include <Adafruit_INA219.h>
#include <DHT.h>

// INA219 for Solar Power Measurement
Adafruit_INA219 ina219;

// DHT Sensor Setup
#define DHTPIN 2      // DHT Sensor connected to digital pin 2
#define DHTTYPE DHT22 // Use DHT11 if using DHT11 sensor
DHT dht(DHTPIN, DHTTYPE);

void setup() {
    Serial.begin(9600);
    Serial.println("Solar Panel Temperature & Humidity Measurement");

    // Initialize INA219
    if (!ina219.begin()) {
        Serial.println("ERROR: INA219 not found! Check wiring.");
        while (1);
    }
    Serial.println("INA219 Sensor Initialized!");

    // Initialize DHT Sensor
    dht.begin();
    Serial.println("DHT Sensor Initialized!");
}

void loop() {
    // **Solar Panel Power Measurement**
    float voltage = ina219.getBusVoltage_V();
    float current_mA = ina219.getCurrent_mA();
    float power_mW = ina219.getPower_mW();
    float current_A =-current_mA / 1000.0; // Convert to Amps
    float power_W = power_mW / 1000.0; // Convert to Watts

    // **Temperature & Humidity Measurement**
    float temperature = dht.readTemperature(); // Celsius
    float humidity = dht.readHumidity(); 

    // Check if the readings are valid
    if (isnan(temperature) || isnan(humidity)) {
        Serial.println("Failed to read from DHT sensor!");
    } else {
        Serial.print("Temperature: ");
        Serial.print(temperature);
        Serial.print(" °C | Humidity: ");
        Serial.print(humidity);
        Serial.println(" %");
    }

    // **Print Solar Panel Data**
    Serial.print("Solar Voltage: ");
    Serial.print(voltage);
    Serial.print(" V | Current: ");
    Serial.print(current_A);
    Serial.print(" A | Power: ");
    Serial.print(power_W);
    Serial.println(" W");

    Serial.println("-----------------------------");
    delay(1000); // Update every 2 seconds
}

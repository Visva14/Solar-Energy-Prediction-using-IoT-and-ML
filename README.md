# Solar Energy Prediction & Weather Monitoring using IoT & Machine Learning

An end-to-end Internet of Things (IoT) and Machine Learning (ML) system designed to monitor real-time environmental factors from a solar panel and predict solar energy generation/consumption. The project integrates physical sensor telemetry (via Arduino and Python) with advanced predictive analytics (using regression models, ensembles, and deep neural networks).

---

## 🌟 Key Features
- **Real-Time Data Logging:** Continuous capture of voltage, current, power, temperature, and humidity from Arduino sensors.
- **Automated Weather API Integration:** Fetches future weather forecasts (temperature/humidity) from OpenWeatherMap.
- **Multi-Model Predictive Analysis:** Implements and compares multiple Machine Learning models, including an Ensemble Voting Regressor and a 1D-Convolutional Neural Network (CNN), to forecast solar energy output based on weather parameters.
- **Dual Firmware Configurations:** Supports both direct Serial output and integrated 16x2 LCD display telemetry.

---

## 📐 System Architecture

```mermaid
graph TD
    A[Solar Panel & DHT22 / INA219 Sensors] -->|Physical Telemetry| B[Arduino Uno MCU]
    B -->|Serial over USB / COM Port| C[Python Logging Client]
    C -->|Real-Time Logging| D[data/Arduino_Sensor_Data.xlsx]
    
    E[OpenWeatherMap API] -->|Forecast Fetch| F[python/weather_forecast.py]
    
    G[Weather & Solar Dataset] -->|Training Data| H[Jupyter Notebook Analysis]
    H -->|Linear Regression| I[Prediction Models]
    H -->|Decision Tree Regressor| I
    H -->|Ensemble: RF + GB + XGB| I
    H -->|Deep Learning: 1D-CNN| I
```

---

## 📁 Repository Structure

```
d:/project/pcl/
├── .gitignore                      # Excludes virtual environments and temporary files
├── README.md                       # Comprehensive project documentation
├── arduino/                        # Microcontroller firmware folder
│   ├── solar_power_sensor/         # Measures solar power via INA219 (serial output only)
│   │   └── solar_power_sensor.ino
│   ├── solar_power_sensor_lcd/     # Measures solar power via INA219 (serial + LCD screen)
│   │   └── solar_power_sensor_lcd.ino
│   └── temp_humidity_power_sensor/ # DHT22 + INA219 telemetry (integrated)
│       └── temp_humidity_power_sensor.ino
├── data/                           # Data storage folder
│   ├── Solar_Energy_Prediction_Data.xlsx  # Subset dataset for training ML models
│   ├── bangalore.xlsx              # Original raw Visual Crossing weather dataset
│   └── Arduino_Sensor_Data.xlsx    # Target spreadsheet for logged sensor readings
├── notebooks/                      # Data science and modeling notebooks
│   └── solar_energy_prediction.ipynb  # Notebook training Linear Regression, Decision Tree, Ensemble & CNN
├── python/                         # Data logging and API utilities
│   ├── data_logger_parsed.py       # Serial logger that parses key-value telemetry to Excel
│   ├── data_logger_csv.py          # Serial logger that parses raw comma-separated readings to Excel
│   └── weather_forecast.py         # Utility script to query weather forecasts from OpenWeatherMap API
└── myenv/                          # Python virtual environment (ignored by git, kept locally)
```

---

## 🔌 Hardware Setup & Specifications

### Components Used:
1. **Arduino Uno** (Microcontroller)
2. **INA219 High-Side Current & Power Sensor** (I2C interface at default address `0x40`)
3. **DHT22 Temperature & Humidity Sensor** (Single-bus digital sensor)
4. **16x2 LCD Character Display** (For live LCD telemetry configuration)
5. **Solar Panel** (Typically 6V-12V, connected as load through the INA219)

### Sensor Wiring Guidelines:

#### DHT22 Configuration:
- **VCC** ➡️ Arduino **5V**
- **GND** ➡️ Arduino **GND**
- **DATA** ➡️ Arduino **Digital Pin 2** (Use a 10kΩ pull-up resistor between VCC and DATA if using raw sensor)

#### INA219 Current/Power Sensor Configuration:
- **VCC** ➡️ Arduino **5V**
- **GND** ➡️ Arduino **GND**
- **SDA** ➡️ Arduino **Analog Pin A4** (or dedicated SDA pin)
- **SCL** ➡️ Arduino **Analog Pin A5** (or dedicated SCL pin)
- **VIN+ / VIN-** ➡️ Placed in-series with the Solar Panel positive terminal and load.

#### 16x2 LCD Display (for LCD variation):
- **RS** ➡️ Digital Pin 12
- **EN** ➡️ Digital Pin 11
- **D4-D7** ➡️ Digital Pins 5, 4, 3, 2

---

## 💻 Software Stack & Setup

### Prerequisites
Make sure you have Python 3.10+ and the Arduino IDE installed.

### Virtual Environment & Dependencies
Initialize your virtual environment and install the required Python packages:

```bash
# Activate your virtual environment (Windows)
myenv\Scripts\activate

# Install dependencies
pip install pyserial openpyxl requests pandas numpy scikit-learn xgboost tensorflow matplotlib seaborn openpyxl
```

---

## 🚀 Running the Project

### Phase 1: Microcontroller Deployment
1. Open the Arduino IDE.
2. Select your sketch of choice from the `arduino/` folder (e.g., `arduino/temp_humidity_power_sensor/temp_humidity_power_sensor.ino`).
3. Compile and upload it to your connected Arduino board.
4. Note down the **COM Port** (e.g., `COM3` or `COM6`).

### Phase 2: Python Data Logging
1. Open `python/data_logger_parsed.py` or `python/data_logger_csv.py`.
2. Set the `COM_PORT` variable to match your Arduino port.
3. Execute the script to start logging telemetry:
   ```bash
   python python/data_logger_parsed.py
   ```
4. Data will be saved progressively to `data/Arduino_Sensor_Data.xlsx`.

### Phase 3: Weather Forecasting
1. Open `python/weather_forecast.py`.
2. Add your OpenWeatherMap developer `api_key`.
3. Run the script to fetch a 5-day weather outlook:
   ```bash
   python python/weather_forecast.py
   ```

### Phase 4: Machine Learning & Prediction
1. Open the Jupyter Notebook environment:
   ```bash
   jupyter notebook
   ```
2. Navigate to `notebooks/solar_energy_prediction.ipynb` and execute the cells.
3. The notebook will:
   - Perform exploratory data analysis (EDA) and print correlation matrices.
   - Clean data, resolve missing entries, and perform cyclical time-based feature engineering.
   - Train and compare:
     - **Linear Regression**
     - **Decision Tree Regressor**
     - **Ensemble Voting Regressor** (Random Forest, Gradient Boosting, XGBoost)
     - **1D Convolutional Neural Network (CNN)**
   - Display visual graphs showing actual vs. predicted solar energy (kWh) alongside absolute prediction errors.

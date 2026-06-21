import serial
from openpyxl import Workbook, load_workbook
from datetime import datetime

COM_PORT = 'COM6'  # Replace with your Arduino port (e.g., COM3 for Windows, /dev/ttyUSB0 for Linux)
BAUD_RATE = 9600
excel_filename = '../data/Arduino_Sensor_Data.xlsx'

ser = serial.Serial(COM_PORT, BAUD_RATE, timeout=1)

# Load or create Excel workbook
try:
    wb = load_workbook(excel_filename)
    sheet = wb.active
except:
    wb = Workbook()
    sheet = wb.active
    headers = ["Timestamp", "Temperature (°C)", "Humidity (%)", "Voltage (V)", "Current (A)", "Power (W)"]
    sheet.append(headers)
    wb.save(excel_filename)

print("Logging Arduino data to Excel... Press Ctrl+C to stop.")

try:
    while True:
        line = ser.readline().decode('utf-8').strip()
        
        if line.startswith("Temperature"):
            # Parsing Temperature and Humidity line
            parts = line.replace('Temperature: ','').replace(' °C | Humidity: ', ',').replace(' %','').split(',')
            if len(parts) == 2:
                temperature, humidity = parts
        elif line.startswith("Solar Voltage"):
            # Parsing Solar Voltage, Current, Power line
            parts = line.replace('Solar Voltage: ','').replace(' V | Current: ',',').replace(' A | Power: ', ',').replace(' W','').split(',')
            if len(parts) == 3:
                voltage, current, power = parts

                # Now we have all values, let's save them to Excel
                from datetime import datetime
                timestamp = datetime.now().strftime('%Y-%m-%d %H:%M:%S')
                row = [timestamp, float(temperature), float(humidity), float(power), float(current), float(voltage)]
                sheet.append(row)
                wb.save(excel_filename)

                print(f"{timestamp}: Data logged -> {row}")

except KeyboardInterrupt:
    print("\nLogging stopped by user.")
finally:
    ser.close()
    wb.save(excel_filename)

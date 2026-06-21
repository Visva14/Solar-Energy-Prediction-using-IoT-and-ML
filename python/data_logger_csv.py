import serial
from openpyxl import Workbook, load_workbook
from datetime import datetime

COM_PORT = "COM3"  # Change to your Arduino port
BAUD_RATE = 9600
excel_filename = '../data/Arduino_Sensor_Data.xlsx'

# Serial Port initialization
ser = serial.Serial(COM_PORT, BAUD_RATE, timeout=1)

# Excel workbook setup
try:
    wb = load_workbook(excel_filename)
    sheet = wb.active
except:
    wb = Workbook()
    sheet = wb.active
    headers = ["Timestamp", "Voltage(V)", "Current(A)", "Power(W)", "Temperature(C)", "Humidity(%)"]
    sheet.append(headers)
    wb.save(excel_filename)

print("Logging data to Excel... Press Ctrl+C to stop.")
try:
    while True:
        line = ser.readline().decode('utf-8').strip()
        if line and "Voltage" not in line and "ERROR" not in line:
            data = line.split(",")
            if len(data) == 5:
                timestamp = datetime.now().strftime('%Y-%m-%d %H:%M:%S')
                row = [timestamp] + data
                sheet.append(row)
                wb.save(excel_filename)
                print(row)
except KeyboardInterrupt:
    print("\nLogging stopped.")
finally:
    ser.close()
    wb.save(excel_filename)

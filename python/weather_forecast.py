import requests

api_key = "your_api_key"
lat, lon = 12.97, 77.59  # Example for Bangalore

url = f"http://api.openweathermap.org/data/2.5/forecast?lat={lat}&lon={lon}&appid={api_key}&units=metric"
response = requests.get(url)
weather_data = response.json()

# Extract temperature, humidity for future timestamps
for forecast in weather_data['list']:
    print(f"Time: {forecast['dt_txt']}, Temp: {forecast['main']['temp']}, Humidity: {forecast['main']['humidity']}")
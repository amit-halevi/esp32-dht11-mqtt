# esp32-dht11-mqtt
# ESP32 Temperature and Humidity Monitor

I built a wireless monitor that measures temperature and humidity.
An ESP32 reads a DHT11 sensor and sends the measurements over Wi-Fi
to a Mosquitto MQTT broker running on a Raspberry Pi.

## Hardware
- DOIT ESP32 DevKit V1
- DHT11 sensor with its data pin connected to GPIO 4
- Raspberry Pi running Mosquitto

## MQTT topics
- `sensor/temperature` — temperature in °C
- `sensor/humidity` — relative humidity in %

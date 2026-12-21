#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

const char* ssid     = "YOUR_WIFI";
const char* wifiPass = "YOUR_WIFI_PASSWORD";
const char* mqttHost = "YOUR_BROKER_IP";
const char* mqttPass = "YOUR_MQTT_PASSWORD";

DHT dht(4, DHT11);
WiFiClient wifi;
PubSubClient mqtt(wifi);


void setup() {
  Serial.begin(115200);
  dht.begin();

  WiFi.setAutoReconnect(true);
  WiFi.begin(ssid, wifiPass);
  mqtt.setServer(mqttHost, 1883);
}

void loop() {
  if (WiFi.status() != WL_CONNECTED){
    Serial.println("Waiting for Wi-Fi...");
    delay(2000);
    return;
  }

  if(!mqtt.connected()){
    if(!mqtt.connect("ESP32_DHT11", "esp32", mqttPass)){
      Serial.print("MQTT error: ");
      Serial.println(mqtt.state());
      delay(3000);
      return;
    }
  }
  mqtt.loop();

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  
  if(isnan(temperature) || isnan(humidity)){
    Serial.println("DHT11 read failed. Check the DATA wire on GPIO4. ");
  } else {
    mqtt.publish("sensor/temperature", String(temperature ,1).c_str());
    mqtt.publish("sensor/humidity", String(humidity ,1).c_str());

    Serial.printf("Temperature: %.1f C | Humidity: %.1f %%\n", temperature, humidity);
  }

  delay(5000);
}
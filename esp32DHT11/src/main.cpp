#include <DHT.h>
#include <cstring> // Required for 16 MHz Adafruit Trinket
#include <bits/basic_string.h>

#define DHT_SENSOR_PIN 15 // The ESP8266 pin D7 connected to DHT11 sensor
#define DHT_SENSOR_TYPE DHT11


DHT dht_sensor(DHT_SENSOR_PIN, DHT_SENSOR_TYPE);


#include <WiFi.h>
#include <PubSubClient.h>
#include <bits/basic_string.h>

const char *ssid = "Koziolki";
const char *password = "xxun7mZajccm";
const char *mqtt_server = "192.168.0.46";
const char *mqtt_username = "dht";
const char *mqtt_password = "lokomotywa";

WiFiClient espClient;
PubSubClient client(espClient);
unsigned long lastMsg = 0;
#define MSG_BUFFER_SIZE (50)
char msg[MSG_BUFFER_SIZE];
int value = 0;

void setup_wifi()
{

  delay(10);
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
  }

  randomSeed(micros());
}

void callback(char *topic, byte *payload, unsigned int length)
{
  if (strcmp(topic, "Mobile") == 0)
  {
    client.publish("Devices/2", "online");
  }
}

void reconnect()
{
  while (!client.connected())
  {
    String clientId = "DHT-";
    clientId += String(random(0xffff), HEX);
    if (client.connect(clientId.c_str(), mqtt_username, mqtt_password))
    {      
      client.subscribe("Mobile");
    }
    else
    {      
      delay(5000);
    }
  }
}

void setup()
{
  dht_sensor.begin();
  Serial.begin(9600);
  setup_wifi();
  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);
  client.subscribe("Mobile");
}


void loop()
{

  if (!client.connected())
  {
    reconnect();
  }
  client.loop();
  unsigned long now = millis();
  if (now - lastMsg > 2000)
  {
    float humi = dht_sensor.readHumidity();
    float temperature_C = dht_sensor.readTemperature();
    lastMsg = now;
    if (!(isnan(temperature_C) || isnan(humi)))
    {    
      snprintf(msg, MSG_BUFFER_SIZE, "%f", humi);
      client.publish("Humidity", msg);
      snprintf(msg, MSG_BUFFER_SIZE, "%f", temperature_C);
      client.publish("Temperature", msg);
    }
  }
}

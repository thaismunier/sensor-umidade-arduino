#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include "DHT.h"

#define DHTPIN 4
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

const char *ssid = WIFI_SSID;
const char *password = WIFI_PASS;

const char *mqtt_server = MQTT_SERVER;
const int mqtt_port = MQTT_PORT;
const char *mqtt_user = MQTT_USER;
const char *mqtt_password = MQTT_PASS;

const char *topic_publish = MQTT_TOPIC;
WiFiClient espClient;
PubSubClient client(espClient);

void setup_wifi()
{
  delay(10);
  Serial.println();
  Serial.print("Conectando na rede Wi-Fi: ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi conectado com sucesso!");
  Serial.print("Endereço IP do ESP32: ");
  Serial.println(WiFi.localIP());
}

void reconnect()
{
  while (!client.connected())
  {
    Serial.print("Tentando conexão com o Broker MQTT... ");

    String clientId = "ESP32-Sensor-";
    clientId += String(random(0xffff), HEX);

    if (client.connect(clientId.c_str(), mqtt_user, mqtt_password))
    {
      Serial.println("Conectado!");
    }
    else
    {
      Serial.print("Falhou, código de erro = ");
      Serial.print(client.state());
      Serial.println(" -> Tentando novamente em 5 segundos.");
      delay(5000);
    }
  }
}

void setup()
{
  Serial.begin(115200);
  dht.begin();

  setup_wifi();

  client.setServer(mqtt_server, mqtt_port);
}

void loop()
{
  if (!client.connected())
  {
    reconnect();
  }
  client.loop();

  static unsigned long ultimaLeitura = 0;
  unsigned long tempoAtual = millis();

  if (tempoAtual - ultimaLeitura > 60000)
  {
    ultimaLeitura = tempoAtual;

    float h = dht.readHumidity();
    float t = dht.readTemperature();

    if (isnan(h) || isnan(t))
    {
      Serial.println("Falha ao ler o sensor DHT22!");
      return;
    }

    String payload = "{";
    payload += "\"umidade\": " + String(h) + ", ";
    payload += "\"temperatura\": " + String(t);
    payload += "}";

    Serial.println("-------------------------");
    Serial.print("Publicando no tópico: ");
    Serial.println(topic_publish);
    Serial.print("Payload: ");
    Serial.println(payload);

    client.publish(topic_publish, payload.c_str());
  }
}
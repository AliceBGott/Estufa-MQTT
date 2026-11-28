//bibliotecas utilizadas
#include "WiFi.h"
#include "PubSubClient.h"
#include "DHTesp.h"

//porta do sensor DHT (temperatura e umidade)
const int DHT_PIN = 15;

//porta LDR (luz)
const int LDR_PIN = 32;


//credenciais da rede virtual Wokwi
//para hardware real, substitua pelos dados da sua rede Wi-Fi
const char* ssid = "Wokwi-GUEST";
const char* password = "";

//Broker MQTT público HiveMQ
//porta padrão MQTT 1883
const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;

// publisher subscriber 
const char* pub_topic = "wokwi_demo_9876/esp32/out";
const char* sub_topic = "wokwi_demo_9876/esp32/in";

//objetos globais
WiFiClient espClient;
DHTesp dhtSensor;
PubSubClient client(espClient);
unsigned long timeMsg = 0; 




void setup() {
  Serial.begin(115200);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");

  pinMode(LDR_PIN, INPUT);
  dhtSensor.setup(DHT_PIN, DHTesp::DHT22);
}

void loop() {
  TempAndHumidity  data = dhtSensor.getTempAndHumidity();
  Serial.println("Temp: " + String(data.temperature, 2) + "°C");
  Serial.println("Humidity: " + String(data.humidity, 1) + "%");
  Serial.println("---");
  delay(10); // para a simulação
}
}
//bibliotecas utilizadas
#include <WiFi.h>
#include <PubSubClient.h>
#include <DHTesp.h>
#include <math.h>

//porta do sensor DHT (temperatura e umidade)
const int DHT_PIN = 15;

//porta LDR (luz)
const int LDR_PIN = 32;

const float deltaTemp = 2.0; //dif de 2°C para envio de mensagem MQTT
const float deltaHum = 3.0; //dif de 3% para envio de mensagem MQTT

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

//variaveis not a number que armazenarão os últimos valores para comapração 
float lastSentTemp = 0.0;
float lastSentHum  = 0.0;

//conexão wifi
void setup_wifi() {
  delay(10);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
}

//reconectar MQTT
void reconnect() {
  while (!client.connected()) {
    String clientId = "ESP32-Estufa-" + String(random(0xffff), HEX);
    Serial.print("Connecting to MQTT as ");
    Serial.print(clientId);
    Serial.print("... ");

    if (client.connect(clientId.c_str())) {
      Serial.println("MQTT conectado");
      client.subscribe(sub_topic);
      Serial.print("Topic Subscribed: ");
      Serial.println(sub_topic);
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);
    }
  }
}

//callback
void callback(char* topic, byte* payload, unsigned int length) {
  Serial.print("Recebido em [");
  Serial.print(topic);
  Serial.print("]: ");
  for (unsigned int i = 0; i < length; i++) {
    Serial.print((char)payload[i]);
  }
  Serial.println();
}

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");

  pinMode(LDR_PIN, INPUT);
  dhtSensor.setup(DHT_PIN, DHTesp::DHT22);

  setup_wifi();

  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
}

void loop() {
    //checagem de conexão MQTT
    if (!client.connected()) {
      reconnect();
    }
    client.loop();

    //leitura do sensor DHT22
    TempAndHumidity  data = dhtSensor.getTempAndHumidity();
    float temp = data.temperature;
    float hum  = data.humidity;

    //leitura da luminosidade do LDR
    int ldrRaw = analogRead(LDR_PIN);

    //verifica alteração significativa de umidade ou temperatura
    //se houver, envia mensagem MQTT com os valores atuais de temperatura, umidade e luminosidade
    if (fabs(data.temperature-lastSentTemp) >= deltaTemp || fabs(data.humidity-lastSentHum) >= deltaHum) {
        char msg[64];
        snprintf(msg, sizeof(msg), "%.2f,%.2f,%d", data.temperature, data.humidity, analogRead(LDR_PIN));
        Serial.print("ALTERACAO SIGNIFICATIVA - PUBLICANDO MQTT: ");
        Serial.println(msg);
    

        if (client.publish(pub_topic, msg)) {
            lastSentTemp = temp;
            lastSentHum  = hum;
        } else {
            Serial.println("Falha ao publicar no broker MQTT.");
        }
    }else {
        Serial.println("Sem alteracao significativa em temperatura ou umidade: envio ignorado.");
  }
}
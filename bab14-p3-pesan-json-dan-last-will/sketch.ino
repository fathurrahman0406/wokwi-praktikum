// Bab XIV - Percobaan 3: Pesan JSON dan Last Will
#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <ArduinoJson.h>

const char* BROKER = "broker.hivemq.com";
const String TOPIK_DASAR = "usu/praktikum/NIM/";   // ganti NIM
const int LED = 2, RELAY = 4;

WiFiClient wifiKlien;
PubSubClient mqtt(wifiKlien);
DHT dht(15, DHT22);
unsigned long tKirim = 0;

void terimaPesan(char* topik, byte* isi, unsigned int pjg) {
  String pesan;
  for (unsigned int i = 0; i < pjg; i++)
    pesan += (char)isi[i];
  pesan.trim();
  Serial.printf("Pesan [%s]: %s\n", topik, pesan.c_str());
  String t = String(topik);
  if (t == TOPIK_DASAR + "led") {
    digitalWrite(LED, pesan == "ON" ? HIGH : LOW);
  } else if (t == TOPIK_DASAR + "relay") {
    digitalWrite(RELAY, pesan == "ON" ? HIGH : LOW);
  }
  mqtt.publish((t + "/status").c_str(), pesan.c_str(), true);
}

void hubungkanWiFi() {
  WiFi.begin("Wokwi-GUEST", "", 6);
  while (WiFi.status() != WL_CONNECTED) delay(250);
  Serial.println("WiFi terhubung");
}

void hubungkanMQTT() {
  String topikStatus = TOPIK_DASAR + "status";
  while (!mqtt.connected()) {
    String id = "esp32-" + String(random(0xffff), HEX);
    // connect(id, willTopic, willQos, willRetain, willMsg)
    if (mqtt.connect(id.c_str(), topikStatus.c_str(),
                     0, true, "offline")) {
      mqtt.publish(topikStatus.c_str(), "online", true);
      mqtt.subscribe((TOPIK_DASAR + "led").c_str());
      mqtt.subscribe((TOPIK_DASAR + "relay").c_str());
      Serial.println("MQTT terhubung (status: online)");
    } else {
      delay(2000);
    }
  }
}

void kirimJSON(float t, float h) {
  JsonDocument doc;
  doc["suhu"] = t;
  doc["kelembapan"] = h;
  doc["led"] = digitalRead(LED);
  doc["uptime_s"] = millis() / 1000;
  char buf[128];
  serializeJson(doc, buf);
  mqtt.publish((TOPIK_DASAR + "data").c_str(), buf);
  Serial.println(buf);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED, OUTPUT);
  pinMode(RELAY, OUTPUT);
  dht.begin();
  hubungkanWiFi();
  mqtt.setServer(BROKER, 1883);
  mqtt.setCallback(terimaPesan);
}

void loop() {
  if (!mqtt.connected()) hubungkanMQTT();
  mqtt.loop();
  if (millis() - tKirim >= 5000) {
    tKirim = millis();
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    if (isnan(t) || isnan(h)) return;
    kirimJSON(t, h);
  }
}

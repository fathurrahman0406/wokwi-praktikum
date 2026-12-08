// Bab XIV - Percobaan 1: Publish data DHT22
#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

const char* BROKER = "broker.hivemq.com";
const String TOPIK_DASAR = "usu/praktikum/NIM/";

WiFiClient wifiKlien;
PubSubClient mqtt(wifiKlien);
DHT dht(15, DHT22);
unsigned long tKirim = 0;

void hubungkanWiFi() {
  WiFi.begin("Wokwi-GUEST", "", 6);
  while (WiFi.status() != WL_CONNECTED) delay(250);
  Serial.println("WiFi terhubung");
}

void hubungkanMQTT() {
  while (!mqtt.connected()) {
    String id = "esp32-" + String(random(0xffff), HEX);
    Serial.print("Menghubungkan MQTT sebagai ");
    Serial.println(id);
    if (mqtt.connect(id.c_str())) {
      Serial.println("MQTT terhubung");
    } else {
      Serial.printf("Gagal, rc=%d\n", mqtt.state());
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  hubungkanWiFi();
  mqtt.setServer(BROKER, 1883);
}

void loop() {
  if (!mqtt.connected()) hubungkanMQTT();
  mqtt.loop();
  if (millis() - tKirim >= 5000) {
    tKirim = millis();
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    if (isnan(t) || isnan(h)) return;
    mqtt.publish((TOPIK_DASAR + "suhu").c_str(),
                 String(t, 1).c_str());
    mqtt.publish((TOPIK_DASAR + "kelembapan").c_str(),
                 String(h, 1).c_str());
    Serial.printf("Terkirim: suhu=%.1f  RH=%.1f\n", t, h);
  }
}

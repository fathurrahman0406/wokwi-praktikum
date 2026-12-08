// Bab XIV - Percobaan 2: Mengendalikan LED dan relay melalui MQTT
#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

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
  while (!mqtt.connected()) {
    String id = "esp32-" + String(random(0xffff), HEX);
    Serial.print("Menghubungkan MQTT sebagai ");
    Serial.println(id);
    if (mqtt.connect(id.c_str())) {
      Serial.println("MQTT terhubung");
      mqtt.subscribe((TOPIK_DASAR + "led").c_str());
      mqtt.subscribe((TOPIK_DASAR + "relay").c_str());
    } else {
      Serial.printf("Gagal, rc=%d\n", mqtt.state());
      delay(2000);
    }
  }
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
    mqtt.publish((TOPIK_DASAR + "suhu").c_str(),
                 String(t, 1).c_str());
    mqtt.publish((TOPIK_DASAR + "kelembapan").c_str(),
                 String(h, 1).c_str());
    Serial.printf("Terkirim: suhu=%.1f  RH=%.1f\n", t, h);
  }
}

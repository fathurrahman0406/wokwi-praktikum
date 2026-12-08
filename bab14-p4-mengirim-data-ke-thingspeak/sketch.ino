// Bab XIV - Percobaan 4: Kirim ke ThingSpeak
#include <WiFi.h>
#include <HTTPClient.h>
#include <DHT.h>

const String API_KEY = "KUNCI_ANDA";
DHT dht(15, DHT22);
unsigned long tKirim = 0;
const unsigned long INTERVAL = 20000;  // >= 15 s

void setup() {
  Serial.begin(115200);
  dht.begin();
  WiFi.begin("Wokwi-GUEST", "", 6);
  while (WiFi.status() != WL_CONNECTED) delay(250);
  Serial.println("WiFi terhubung");
}

void loop() {
  if (millis() - tKirim < INTERVAL) return;
  tKirim = millis();
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (isnan(t) || isnan(h)) return;

  String url = "http://api.thingspeak.com/update?api_key="
               + API_KEY + "&field1=" + String(t, 1)
               + "&field2=" + String(h, 1);
  HTTPClient http;
  http.begin(url);
  int kode = http.GET();
  String balasan = http.getString();
  http.end();
  Serial.printf("T=%.1f H=%.1f -> HTTP %d, entry=%s\n",
                t, h, kode, balasan.c_str());
}

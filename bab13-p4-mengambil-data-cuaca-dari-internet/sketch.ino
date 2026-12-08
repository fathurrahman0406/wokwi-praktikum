// Bab XIII - Percobaan 4: Data cuaca via HTTPS
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

const char* URL =
  "https://api.open-meteo.com/v1/forecast"
  "?latitude=3.59&longitude=98.67&current_weather=true";

void ambilCuaca() {
  WiFiClientSecure klien;
  klien.setInsecure();          // tanpa verifikasi sertifikat
  HTTPClient http;
  http.begin(klien, URL);
  int kode = http.GET();
  Serial.printf("Kode HTTP: %d\n", kode);
  if (kode == 200) {
    String isi = http.getString();
    JsonDocument doc;
    DeserializationError err = deserializeJson(doc, isi);
    if (err) {
      Serial.print("JSON error: ");
      Serial.println(err.c_str());
    } else {
      float suhu = doc["current_weather"]["temperature"];
      float angin = doc["current_weather"]["windspeed"];
      int kodeCuaca = doc["current_weather"]["weathercode"];
      Serial.printf("Medan: %.1f C, angin %.1f km/j, "
                    "kode %d\n",
                    suhu, angin, kodeCuaca);
    }
  }
  http.end();
}

void setup() {
  Serial.begin(115200);
  WiFi.begin("Wokwi-GUEST", "", 6);
  while (WiFi.status() != WL_CONNECTED) delay(250);
  Serial.println("WiFi terhubung");
  ambilCuaca();
}

void loop() {
  static unsigned long tLalu = millis();
  if (millis() - tLalu >= 60000) {
    tLalu = millis();
    ambilCuaca();
  }
}

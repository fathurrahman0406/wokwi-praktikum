// Bab XIII - Percobaan 2: Koneksi WiFi
#include <WiFi.h>

const char* SSID = "Wokwi-GUEST";
const char* PASS = "";

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);

  Serial.println("Memindai jaringan...");
  int n = WiFi.scanNetworks();
  for (int i = 0; i < n; i++) {
    Serial.printf("%d. %s (%d dBm)\n", i + 1,
                  WiFi.SSID(i).c_str(), WiFi.RSSI(i));
  }

  Serial.print("Menghubungkan ke ");
  Serial.println(SSID);
  WiFi.begin(SSID, PASS, 6);
  unsigned long mulai = millis();
  while (WiFi.status() != WL_CONNECTED) {
    delay(250);
    Serial.print(".");
    if (millis() - mulai > 15000) {
      Serial.println("\nGagal terhubung!");
      return;
    }
  }
  Serial.println("\nTerhubung!");
  Serial.print("Alamat IP : ");
  Serial.println(WiFi.localIP());
  Serial.print("Gateway   : ");
  Serial.println(WiFi.gatewayIP());
  Serial.print("RSSI      : ");
  Serial.println(WiFi.RSSI());
  Serial.print("MAC       : ");
  Serial.println(WiFi.macAddress());
  Serial.printf("Waktu koneksi: %lu ms\n", millis() - mulai);
}

void loop() { }

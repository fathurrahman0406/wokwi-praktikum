// Bab VII - Percobaan 1: Sensor DHT22
#include <DHT.h>

#define PIN_DHT 2
#define TIPE_DHT DHT22
DHT dht(PIN_DHT, TIPE_DHT);

void setup() {
  Serial.begin(9600);
  dht.begin();
  Serial.println("Pembacaan DHT22");
}

void loop() {
  delay(2000);                    // DHT22 maks 0,5 Hz
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  if (isnan(h) || isnan(t)) {
    Serial.println("Gagal membaca sensor!");
    return;
  }
  float hi = dht.computeHeatIndex(t, h, false);
  Serial.print("Suhu: ");
  Serial.print(t, 1);
  Serial.print(" C  Kelembapan: ");
  Serial.print(h, 1);
  Serial.print(" %  Indeks panas: ");
  Serial.print(hi, 1);
  Serial.println(" C");
}

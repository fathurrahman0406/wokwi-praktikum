// Bab X - Percobaan 1: I2C scanner
#include <Wire.h>

void setup() {
  Serial.begin(9600);
  Wire.begin();
  Serial.println("Memindai bus I2C...");
  int jumlah = 0;
  for (byte alamat = 1; alamat < 127; alamat++) {
    Wire.beginTransmission(alamat);
    if (Wire.endTransmission() == 0) {
      Serial.print("Perangkat ditemukan di 0x");
      if (alamat < 16) Serial.print("0");
      Serial.println(alamat, HEX);
      jumlah++;
    }
  }
  Serial.print("Selesai. Jumlah perangkat: ");
  Serial.println(jumlah);
}

void loop() { }

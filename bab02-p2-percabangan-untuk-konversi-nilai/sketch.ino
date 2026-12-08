// Bab II - Percobaan 2: Konversi nilai angka ke huruf
void setup() {
  Serial.begin(9600);
  Serial.println("Masukkan nilai 0-100:");
}

void loop() {
  if (Serial.available() > 0) {
    int nilai = Serial.parseInt();
    while (Serial.available()) Serial.read(); // bersihkan
    Serial.print("Nilai ");
    Serial.print(nilai);
    Serial.print(" -> ");
    if (nilai < 0 || nilai > 100) {
      Serial.println("tidak valid");
    } else if (nilai >= 80) {
      Serial.println("A");
    } else if (nilai >= 70) {
      Serial.println("B");
    } else if (nilai >= 60) {
      Serial.println("C");
    } else if (nilai >= 50) {
      Serial.println("D");
    } else {
      Serial.println("E");
    }
  }
}

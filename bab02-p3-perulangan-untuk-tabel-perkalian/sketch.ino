// Bab II - Percobaan 3: Tabel perkalian
void setup() {
  Serial.begin(9600);
  for (int i = 1; i <= 5; i++) {
    for (int j = 1; j <= 5; j++) {
      Serial.print(i * j);
      Serial.print('\t');      // tab pemisah kolom
    }
    Serial.println();
  }

  int k = 10;
  Serial.print("Hitung mundur: ");
  while (k > 0) {
    Serial.print(k);
    Serial.print(' ');
    k--;
  }
  Serial.println("Selesai!");
}

void loop() {
}

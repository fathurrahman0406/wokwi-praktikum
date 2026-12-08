// Bab III - Percobaan 5: Efek knight rider
int led[8] = {2, 3, 4, 5, 6, 7, 8, 9};

void tampil(byte pola) {
  for (int b = 0; b < 8; b++) {
    digitalWrite(led[b], (pola >> b) & 1);
  }
}

void setup() {
  for (int i = 0; i < 8; i++) pinMode(led[i], OUTPUT);
}

void loop() {
  byte pola = 0b00000011;      // dua LED menyala
  for (int i = 0; i < 6; i++) {
    tampil(pola);
    pola = pola << 1;           // geser ke kiri
    delay(100);
  }
  for (int i = 0; i < 6; i++) {
    tampil(pola);
    pola = pola >> 1;           // geser ke kanan
    delay(100);
  }
}

// Bab XI - Percobaan 1: Seven segment 1 digit
const int pinSeg[8] = {2, 3, 4, 5, 6, 7, 8, 9}; // a..g, dp
const byte kode[10] = {
  0x3F, 0x06, 0x5B, 0x4F, 0x66,
  0x6D, 0x7D, 0x07, 0x7F, 0x6F
};

void tampilAngka(int n, bool titik) {
  byte pola = kode[n];
  for (int i = 0; i < 7; i++) {
    digitalWrite(pinSeg[i], bitRead(pola, i));
  }
  digitalWrite(pinSeg[7], titik);
}

void setup() {
  for (int i = 0; i < 8; i++) pinMode(pinSeg[i], OUTPUT);
}

void loop() {
  for (int n = 0; n <= 9; n++) {
    tampilAngka(n, n % 2 == 0);
    delay(700);
  }
}

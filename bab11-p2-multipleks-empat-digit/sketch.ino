// Bab XI - Percobaan 2: Multipleks 4 digit
const int pinSeg[7] = {2, 3, 4, 5, 6, 7, 8};
const int pinDig[4] = {10, 11, 12, 13};
const byte kode[10] = {
  0x3F, 0x06, 0x5B, 0x4F, 0x66,
  0x6D, 0x7D, 0x07, 0x7F, 0x6F
};
int nilai = 0;
unsigned long tHitung = 0;

void matikanSemua() {
  for (int d = 0; d < 4; d++) digitalWrite(pinDig[d], HIGH);
}

void tampil(int angka) {
  int digit[4] = { angka / 1000, (angka / 100) % 10,
                   (angka / 10) % 10, angka % 10 };
  for (int d = 0; d < 4; d++) {
    matikanSemua();
    for (int s = 0; s < 7; s++) {
      digitalWrite(pinSeg[s], bitRead(kode[digit[d]], s));
    }
    digitalWrite(pinDig[d], LOW);   // aktifkan digit (CC)
    delay(3);
  }
}

void setup() {
  for (int i = 0; i < 7; i++) pinMode(pinSeg[i], OUTPUT);
  for (int i = 0; i < 4; i++) pinMode(pinDig[i], OUTPUT);
}

void loop() {
  if (millis() - tHitung >= 100) {
    tHitung = millis();
    nilai = (nilai + 1) % 10000;
  }
  tampil(nilai);
}

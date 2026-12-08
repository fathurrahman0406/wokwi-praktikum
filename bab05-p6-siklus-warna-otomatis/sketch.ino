// Bab V - Percobaan 6: Siklus warna
const int PIN_R = 11, PIN_G = 10, PIN_B = 9;

void setWarna(int r, int g, int b) {
  analogWrite(PIN_R, r);
  analogWrite(PIN_G, g);
  analogWrite(PIN_B, b);
}

void setup() { }

void loop() {
  for (int i = 0; i < 256; i++) {   // merah -> hijau
    setWarna(255 - i, i, 0); delay(10);
  }
  for (int i = 0; i < 256; i++) {   // hijau -> biru
    setWarna(0, 255 - i, i); delay(10);
  }
  for (int i = 0; i < 256; i++) {   // biru -> merah
    setWarna(i, 0, 255 - i); delay(10);
  }
}

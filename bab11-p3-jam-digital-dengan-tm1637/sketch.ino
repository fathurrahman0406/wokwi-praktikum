// Bab XI - Percobaan 3: Jam digital TM1637
#include <TM1637Display.h>

TM1637Display layar(2, 3);   // CLK, DIO
int jam = 12, menit = 59, detik = 50;
unsigned long tDetik = 0;
bool titikDua = true;

void setup() {
  layar.setBrightness(5);
}

void loop() {
  if (millis() - tDetik >= 1000) {
    tDetik += 1000;
    detik++;
    if (detik == 60) { detik = 0; menit++; }
    if (menit == 60) { menit = 0; jam++; }
    if (jam == 24) jam = 0;
    titikDua = !titikDua;
    int tampil = jam * 100 + menit;
    layar.showNumberDecEx(tampil, titikDua ? 0b01000000 : 0,
                          true);
  }
}

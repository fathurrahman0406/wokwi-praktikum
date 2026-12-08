// Bab X - Percobaan 6: Grafik bergulir pada OLED
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 oled(128, 64, &Wire, -1);
const int N = 128;
byte riwayat[N];

void setup() {
  oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  oled.setTextColor(SSD1306_WHITE);
  for (int i = 0; i < N; i++) riwayat[i] = 63;
}

void loop() {
  int adc = analogRead(A0);
  int persen = map(adc, 0, 1023, 0, 100);
  for (int i = 0; i < N - 1; i++) riwayat[i] = riwayat[i + 1];
  riwayat[N - 1] = map(adc, 0, 1023, 63, 24);

  oled.clearDisplay();
  oled.setTextSize(1);
  oled.setCursor(0, 0);
  oled.print("ADC: ");
  oled.print(adc);
  oled.print("  ");
  oled.print(persen);
  oled.print("%");
  oled.drawRect(0, 12, 128, 8, SSD1306_WHITE);
  oled.fillRect(2, 14, map(adc, 0, 1023, 0, 124), 4,
                SSD1306_WHITE);
  for (int x = 1; x < N; x++) {
    oled.drawLine(x - 1, riwayat[x - 1], x, riwayat[x],
                  SSD1306_WHITE);
  }
  oled.display();
  delay(50);
}

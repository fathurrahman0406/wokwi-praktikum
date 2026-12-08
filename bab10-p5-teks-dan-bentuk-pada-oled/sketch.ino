// Bab X - Percobaan 5: OLED teks dan bentuk
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 oled(128, 64, &Wire, -1);

void setup() {
  Serial.begin(9600);
  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED tidak ditemukan");
    while (true);
  }
  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);
  oled.setTextSize(1);
  oled.setCursor(0, 0);
  oled.println("Praktikum Bab X");
  oled.setTextSize(2);
  oled.setCursor(0, 14);
  oled.println("OLED!");
  oled.drawRect(80, 12, 40, 20, SSD1306_WHITE);
  oled.fillCircle(100, 48, 10, SSD1306_WHITE);
  oled.drawLine(0, 63, 70, 36, SSD1306_WHITE);
  oled.display();
}

void loop() { }

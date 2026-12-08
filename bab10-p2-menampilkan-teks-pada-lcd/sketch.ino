// Bab X - Percobaan 2: LCD 16x2 I2C
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
unsigned long tLalu = 0;
int detik = 0;

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Praktikum Bab X");
  lcd.setCursor(0, 1);
  lcd.print("Waktu: ");
}

void loop() {
  if (millis() - tLalu >= 1000) {
    tLalu = millis();
    detik++;
    lcd.setCursor(7, 1);
    lcd.print(detik);
    lcd.print(" s   ");   // spasi menghapus sisa angka
  }
}

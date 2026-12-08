// Bab X - Percobaan 3: Karakter khusus & scroll
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);

byte derajat[8] = {
  0b01100, 0b10010, 0b10010, 0b01100,
  0b00000, 0b00000, 0b00000, 0b00000
};
byte hati[8] = {
  0b00000, 0b01010, 0b11111, 0b11111,
  0b11111, 0b01110, 0b00100, 0b00000
};

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.createChar(0, derajat);
  lcd.createChar(1, hati);
  lcd.setCursor(0, 0);
  lcd.print("Suhu 27");
  lcd.write(0);
  lcd.print("C ");
  lcd.write(1);
  delay(2000);
}

void loop() {
  lcd.clear();
  lcd.setCursor(16, 1);
  lcd.print("Selamat Datang di Lab Mikrokontroler");
  for (int i = 0; i < 52; i++) {
    lcd.scrollDisplayLeft();
    delay(250);
  }
}

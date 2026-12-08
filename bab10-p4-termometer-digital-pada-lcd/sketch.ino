// Bab X - Percobaan 4: Termometer digital LCD
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
DHT dht(2, DHT22);
byte derajat[8] = {12, 18, 18, 12, 0, 0, 0, 0};
unsigned long tBaca = 0;

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.createChar(0, derajat);
  dht.begin();
  lcd.print("Termometer");
  lcd.setCursor(0, 1);
  lcd.print("Memuat...");
}

void loop() {
  if (millis() - tBaca < 2000) return;
  tBaca = millis();
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  lcd.clear();
  if (isnan(t) || isnan(h)) {
    lcd.print("Sensor error!");
    return;
  }
  lcd.setCursor(0, 0);
  lcd.print("Suhu : ");
  lcd.print(t, 1);
  lcd.write(0);
  lcd.print("C");
  lcd.setCursor(0, 1);
  lcd.print("Lembap: ");
  lcd.print(h, 1);
  lcd.print("%");
}

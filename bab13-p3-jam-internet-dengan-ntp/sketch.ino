// Bab XIII - Percobaan 3: Jam NTP
#include <WiFi.h>
#include <time.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
const long OFFSET_WIB = 7 * 3600;
const char* hari[] = {"Min", "Sen", "Sel", "Rab",
                      "Kam", "Jum", "Sab"};

void setup() {
  Serial.begin(115200);
  lcd.init();
  lcd.backlight();
  lcd.print("Hubungkan WiFi");
  WiFi.begin("Wokwi-GUEST", "", 6);
  while (WiFi.status() != WL_CONNECTED) delay(250);
  configTime(OFFSET_WIB, 0, "pool.ntp.org");
  lcd.clear();
  lcd.print("Sinkron NTP...");
}

void loop() {
  struct tm w;
  if (!getLocalTime(&w)) {
    Serial.println("Gagal mengambil waktu");
    delay(1000);
    return;
  }
  char baris1[17], baris2[17];
  snprintf(baris1, sizeof(baris1), "%s %02d/%02d/%04d",
           hari[w.tm_wday], w.tm_mday, w.tm_mon + 1,
           w.tm_year + 1900);
  snprintf(baris2, sizeof(baris2), "%02d:%02d:%02d WIB",
           w.tm_hour, w.tm_min, w.tm_sec);
  lcd.setCursor(0, 0); lcd.print(baris1);
  lcd.setCursor(0, 1); lcd.print(baris2);
  Serial.printf("%s  %s\n", baris1, baris2);
  delay(1000);
}

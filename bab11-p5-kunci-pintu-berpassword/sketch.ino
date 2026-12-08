// Bab XI - Percobaan 5: Kunci pintu password
#include <Keypad.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

char tombol[4][4] = {
  {'1','2','3','A'}, {'4','5','6','B'},
  {'7','8','9','C'}, {'*','0','#','D'}
};
byte pinBaris[4] = {9, 8, 7, 6};
byte pinKolom[4] = {5, 4, 3, 2};
Keypad keypad(makeKeymap(tombol), pinBaris, pinKolom, 4, 4);
LiquidCrystal_I2C lcd(0x27, 16, 2);

const String PASSWORD = "2580";
const int HIJAU = 10, MERAH = 11, BUZZER = 12;
String masukan = "";
int gagal = 0;

void layarAwal() {
  lcd.clear();
  lcd.print("Masukkan PIN:");
  lcd.setCursor(0, 1);
  masukan = "";
}

void setup() {
  lcd.init();
  lcd.backlight();
  pinMode(HIJAU, OUTPUT);
  pinMode(MERAH, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  layarAwal();
}

void loop() {
  char k = keypad.getKey();
  if (!k) return;
  tone(BUZZER, 2000, 50);            // bunyi klik
  if (k == '*') {
    layarAwal();
  } else if (k == '#') {
    lcd.clear();
    if (masukan == PASSWORD) {
      lcd.print("Akses DITERIMA");
      digitalWrite(HIJAU, HIGH);
      gagal = 0;
      delay(3000);
      digitalWrite(HIJAU, LOW);
    } else {
      gagal++;
      lcd.print("PIN SALAH (");
      lcd.print(gagal);
      lcd.print(")");
      digitalWrite(MERAH, HIGH);
      tone(BUZZER, 400, 800);
      delay(1500);
      digitalWrite(MERAH, LOW);
      if (gagal >= 3) {
        lcd.clear();
        lcd.print("Terkunci 10 s");
        delay(10000);
        gagal = 0;
      }
    }
    layarAwal();
  } else if (masukan.length() < 8) {
    masukan += k;
    lcd.print('*');                  // sembunyikan PIN
  }
}

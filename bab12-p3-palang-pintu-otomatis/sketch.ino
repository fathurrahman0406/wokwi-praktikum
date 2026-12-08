// Bab XII - Percobaan 3: Palang pintu otomatis
#include <Servo.h>
Servo palang;
const int TRIG = 6, ECHO = 7, HIJAU = 4, MERAH = 5;
const unsigned long TUNDA_TUTUP = 3000;
bool terbuka = false;
unsigned long tTerakhirAda = 0;

float ukurJarak() {
  digitalWrite(TRIG, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  unsigned long d = pulseIn(ECHO, HIGH, 30000UL);
  return d == 0 ? 999 : d / 58.0;
}

void gerakPalang(int dari, int ke) {
  int langkah = dari < ke ? 1 : -1;
  for (int s = dari; s != ke; s += langkah) {
    palang.write(s);
    delay(8);
  }
  palang.write(ke);
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT);
  pinMode(HIJAU, OUTPUT); pinMode(MERAH, OUTPUT);
  palang.attach(9);
  palang.write(0);
  digitalWrite(MERAH, HIGH);
}

void loop() {
  float jarak = ukurJarak();
  bool ada = jarak < 30;
  if (ada) tTerakhirAda = millis();

  if (ada && !terbuka) {
    Serial.println("Kendaraan terdeteksi, palang dibuka");
    gerakPalang(0, 90);
    terbuka = true;
    digitalWrite(HIJAU, HIGH); digitalWrite(MERAH, LOW);
  }
  if (!ada && terbuka &&
      millis() - tTerakhirAda >= TUNDA_TUTUP) {
    Serial.println("Palang ditutup");
    gerakPalang(90, 0);
    terbuka = false;
    digitalWrite(HIJAU, LOW); digitalWrite(MERAH, HIGH);
  }
  delay(100);
}

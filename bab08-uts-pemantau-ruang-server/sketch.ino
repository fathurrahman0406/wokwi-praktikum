// UTS - Contoh penyelesaian pemantau ruang server
#include <DHT.h>
DHT dht(4, DHT22);

const int HIJAU = 8, KUNING = 9, MERAH = 10;
const int BUZZER = 11, TOMBOL = 2;

volatile bool mintaBisu = false;
unsigned long tBaca = 0, tKedip = 0, tBisu = 0;
bool bisu = false, merahNyala = false;
float suhu = 0, lembap = 0;
float ambang = 32;

void isrBisu() { mintaBisu = true; }

void setup() {
  Serial.begin(9600);
  dht.begin();
  pinMode(HIJAU, OUTPUT);
  pinMode(KUNING, OUTPUT);
  pinMode(MERAH, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(TOMBOL, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(TOMBOL),
                  isrBisu, FALLING);
}

void loop() {
  unsigned long now = millis();

  // 1. baca sensor dan potensiometer setiap 2 detik
  if (now - tBaca >= 2000) {
    tBaca = now;
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    if (!isnan(t) && !isnan(h)) { suhu = t; lembap = h; }
    ambang = map(analogRead(A0), 0, 1023, 300, 400) / 10.0;
    Serial.print("Suhu="); Serial.print(suhu, 1);
    Serial.print(" C  RH="); Serial.print(lembap, 1);
    Serial.print(" %  Ambang="); Serial.print(ambang, 1);
    Serial.println(bisu ? " C  [BISU]" : " C");
  }

  // 2. tangani tombol bisu
  if (mintaBisu) {
    mintaBisu = false;
    bisu = true;
    tBisu = now;
  }
  if (bisu && now - tBisu >= 30000) bisu = false;

  // 3. logika indikator
  bool bahaya = suhu >= ambang;
  digitalWrite(HIJAU, suhu < 27);
  digitalWrite(KUNING, suhu >= 27 && !bahaya);

  if (bahaya) {
    if (now - tKedip >= 250) {
      tKedip = now;
      merahNyala = !merahNyala;
      digitalWrite(MERAH, merahNyala);
    }
    if (!bisu) tone(BUZZER, 1500); else noTone(BUZZER);
  } else {
    digitalWrite(MERAH, LOW);
    noTone(BUZZER);
  }
}

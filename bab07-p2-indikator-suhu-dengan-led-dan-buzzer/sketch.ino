// Bab VII - Percobaan 2: Indikator suhu
#include <DHT.h>
DHT dht(2, DHT22);
const int HIJAU = 8, KUNING = 9, MERAH = 10, BUZZER = 11;

void setLampu(int h, int k, int m) {
  digitalWrite(HIJAU, h);
  digitalWrite(KUNING, k);
  digitalWrite(MERAH, m);
}

void setup() {
  Serial.begin(9600);
  dht.begin();
  pinMode(HIJAU, OUTPUT);
  pinMode(KUNING, OUTPUT);
  pinMode(MERAH, OUTPUT);
  pinMode(BUZZER, OUTPUT);
}

void loop() {
  float t = dht.readTemperature();
  if (isnan(t)) return;
  Serial.print("Suhu = ");
  Serial.print(t, 1);
  if (t < 28) {
    setLampu(HIGH, LOW, LOW);
    noTone(BUZZER);
    Serial.println(" -> NORMAL");
  } else if (t < 35) {
    setLampu(LOW, HIGH, LOW);
    noTone(BUZZER);
    Serial.println(" -> HANGAT");
  } else {
    setLampu(LOW, LOW, HIGH);
    tone(BUZZER, 1000);
    Serial.println(" -> PANAS! Alarm aktif");
  }
  delay(2000);
}

// Bab IX - Percobaan 3: Kompensasi suhu
#include <DHT.h>
DHT dht(2, DHT22);
const int TRIG = 9, ECHO = 10;

unsigned long ukurDurasi() {
  digitalWrite(TRIG, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  return pulseIn(ECHO, HIGH, 30000UL);
}

void setup() {
  Serial.begin(9600);
  dht.begin();
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
}

void loop() {
  float suhu = dht.readTemperature();
  if (isnan(suhu)) suhu = 20;
  float v = 331.3 + 0.606 * suhu;          // m/s
  unsigned long d = ukurDurasi();
  float jarakTetap = d * 0.0343 / 2.0;     // v = 343 m/s
  float jarakKomp  = d * (v / 10000.0) / 2.0;

  Serial.print("T="); Serial.print(suhu, 1);
  Serial.print(" C  v="); Serial.print(v, 1);
  Serial.print(" m/s  Tanpa komp=");
  Serial.print(jarakTetap, 1);
  Serial.print(" cm  Dengan komp=");
  Serial.print(jarakKomp, 1);
  Serial.println(" cm");
  delay(2000);
}

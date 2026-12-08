// Bab VII - Percobaan 3: Sensor cahaya LDR
const float GAMMA = 0.7;
const float RL10 = 50;     // kOhm pada 10 lux

void setup() {
  Serial.begin(9600);
  pinMode(7, INPUT);
}

void loop() {
  int adc = analogRead(A0);
  float volt = adc / 1024.0 * 5.0;
  float hambatan = 2000.0 * volt / (1.0 - volt / 5.0);
  float lux = pow(RL10 * 1e3 * pow(10, GAMMA) / hambatan,
                  1.0 / GAMMA);
  Serial.print("ADC=");
  Serial.print(adc);
  Serial.print("  V=");
  Serial.print(volt, 2);
  Serial.print("  R=");
  Serial.print(hambatan, 0);
  Serial.print(" ohm  Lux=");
  Serial.print(lux, 1);
  Serial.print("  DO=");
  Serial.println(digitalRead(7));
  delay(500);
}

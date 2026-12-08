// Bab V - Percobaan 5: Pengatur warna RGB
const int PIN_R = 11, PIN_G = 10, PIN_B = 9;

void setup() {
  Serial.begin(9600);
}

void loop() {
  int r = analogRead(A0) / 4;   // 0-1023 -> 0-255
  int g = analogRead(A1) / 4;
  int b = analogRead(A2) / 4;
  analogWrite(PIN_R, r);
  analogWrite(PIN_G, g);
  analogWrite(PIN_B, b);
  Serial.print("R="); Serial.print(r);
  Serial.print(" G="); Serial.print(g);
  Serial.print(" B="); Serial.println(b);
  delay(200);
}

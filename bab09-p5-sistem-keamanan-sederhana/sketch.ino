// Bab IX - Percobaan 5: Sistem keamanan
const int PIR = 2, TRIG = 9, ECHO = 10;
const int LED = 7, BUZZER = 8;

float ukurJarak() {
  digitalWrite(TRIG, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  unsigned long d = pulseIn(ECHO, HIGH, 30000UL);
  return d == 0 ? 999 : d / 58.0;
}

void setup() {
  Serial.begin(9600);
  pinMode(PIR, INPUT);
  pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT);
  pinMode(LED, OUTPUT); pinMode(BUZZER, OUTPUT);
}

void loop() {
  bool gerak = digitalRead(PIR) == HIGH;
  float jarak = ukurJarak();
  bool alarm = gerak && jarak < 50;
  digitalWrite(LED, alarm);
  if (alarm) tone(BUZZER, 880); else noTone(BUZZER);
  Serial.print("Gerak="); Serial.print(gerak);
  Serial.print("  Jarak="); Serial.print(jarak, 1);
  Serial.println(alarm ? "  >>> ALARM!" : "");
  delay(200);
}

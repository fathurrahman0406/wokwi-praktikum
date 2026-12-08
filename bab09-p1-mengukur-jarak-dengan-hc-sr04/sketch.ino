// Bab IX - Percobaan 1: Sensor ultrasonik HC-SR04
const int TRIG = 9;
const int ECHO = 10;

float ukurJarak() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  unsigned long durasi = pulseIn(ECHO, HIGH, 30000UL);
  if (durasi == 0) return -1;      // di luar jangkauan
  return durasi * 0.0343 / 2.0;
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
}

void loop() {
  float jarak = ukurJarak();
  if (jarak < 0) {
    Serial.println("Di luar jangkauan");
  } else {
    Serial.print("Jarak: ");
    Serial.print(jarak, 1);
    Serial.println(" cm");
  }
  delay(500);
}

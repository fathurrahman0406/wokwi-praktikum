// Bab IX - Percobaan 2: Alarm parkir
const int TRIG = 9, ECHO = 10, BUZZER = 8;
const int HIJAU = 5, KUNING = 6, MERAH = 7;
unsigned long tBunyi = 0;
bool bunyi = false;

float ukurJarak() {
  digitalWrite(TRIG, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  unsigned long d = pulseIn(ECHO, HIGH, 30000UL);
  return d == 0 ? 999 : d / 58.0;
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT);
  pinMode(HIJAU, OUTPUT); pinMode(KUNING, OUTPUT);
  pinMode(MERAH, OUTPUT); pinMode(BUZZER, OUTPUT);
}

void loop() {
  float jarak = ukurJarak();
  int jeda;                        // jeda bunyi (ms)
  if (jarak > 100)      jeda = 0;  // aman, tanpa bunyi
  else if (jarak > 50)  jeda = 600;
  else if (jarak > 20)  jeda = 250;
  else                  jeda = 1;  // bunyi terus

  digitalWrite(HIJAU, jarak > 100);
  digitalWrite(KUNING, jarak <= 100 && jarak > 20);
  digitalWrite(MERAH, jarak <= 20);

  if (jeda == 0) {
    noTone(BUZZER);
  } else if (jeda == 1) {
    tone(BUZZER, 2000);
  } else if (millis() - tBunyi >= (unsigned long)jeda) {
    tBunyi = millis();
    bunyi = !bunyi;
    if (bunyi) tone(BUZZER, 2000); else noTone(BUZZER);
  }

  Serial.print("Jarak: ");
  Serial.print(jarak, 1);
  Serial.println(" cm");
  delay(60);
}

// Bab V - Percobaan 2: Bar level
int led[6] = {2, 3, 4, 5, 6, 7};

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < 6; i++) pinMode(led[i], OUTPUT);
}

void loop() {
  int adc = analogRead(A0);
  int level = map(adc, 0, 1023, 0, 6);
  for (int i = 0; i < 6; i++) {
    digitalWrite(led[i], i < level ? HIGH : LOW);
  }
  Serial.print("Level: ");
  Serial.println(level);
  delay(100);
}

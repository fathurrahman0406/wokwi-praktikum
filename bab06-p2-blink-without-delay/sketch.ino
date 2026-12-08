// Bab VI - Percobaan 2: Blink tanpa delay
const int LED1 = 13, LED2 = 12, TOMBOL = 2;
unsigned long waktuLalu = 0;
const unsigned long INTERVAL = 2000;
bool statusLed1 = false;

void setup() {
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(TOMBOL, INPUT_PULLUP);
}

void loop() {
  unsigned long sekarang = millis();
  if (sekarang - waktuLalu >= INTERVAL) {
    waktuLalu = sekarang;
    statusLed1 = !statusLed1;
    digitalWrite(LED1, statusLed1);
  }
  digitalWrite(LED2, digitalRead(TOMBOL) == LOW);
}

// Bab V - Percobaan 3: Fading LED
const int LED = 9;

void setup() {
  pinMode(LED, OUTPUT);
}

void loop() {
  for (int n = 0; n <= 255; n += 5) {
    analogWrite(LED, n);
    delay(30);
  }
  for (int n = 255; n >= 0; n -= 5) {
    analogWrite(LED, n);
    delay(30);
  }
}

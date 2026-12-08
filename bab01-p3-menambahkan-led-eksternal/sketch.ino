// Bab I - Percobaan 2: Blink LED bawaan
void setup() {
  pinMode(LED_BUILTIN, OUTPUT);   // pin 13 sebagai keluaran
}

void loop() {
  digitalWrite(LED_BUILTIN, HIGH); // LED menyala
  delay(1000);                     // tunggu 1 detik
  digitalWrite(LED_BUILTIN, LOW);  // LED padam
  delay(1000);                     // tunggu 1 detik
}

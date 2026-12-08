// Bab VI - Percobaan 1: Program dengan delay()
void setup() {
  pinMode(13, OUTPUT);
  pinMode(12, OUTPUT);
  pinMode(2, INPUT_PULLUP);
}

void loop() {
  digitalWrite(13, HIGH);
  delay(2000);
  digitalWrite(13, LOW);
  delay(2000);
  // tombol hanya diperiksa setiap 4 detik!
  digitalWrite(12, digitalRead(2) == LOW);
}

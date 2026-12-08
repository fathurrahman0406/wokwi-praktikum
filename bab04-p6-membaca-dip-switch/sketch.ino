// Bab IV - Percobaan 6: Membaca DIP switch 8 bit
int sw[8] = {9, 8, 7, 6, 5, 4, 3, 2};  // saklar 1..8

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < 8; i++) pinMode(sw[i], INPUT_PULLUP);
}

void loop() {
  byte nilai = 0;
  for (int i = 0; i < 8; i++) {
    if (digitalRead(sw[i]) == LOW) bitSet(nilai, i);
  }
  Serial.print("Biner: ");
  for (int b = 7; b >= 0; b--)
    Serial.print(bitRead(nilai, b));
  Serial.print("  Desimal: ");
  Serial.println(nilai);
  delay(500);
}

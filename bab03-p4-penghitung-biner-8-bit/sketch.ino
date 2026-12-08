// Bab III - Percobaan 4: Penghitung biner 8 bit
int led[8] = {2, 3, 4, 5, 6, 7, 8, 9};

void tampilBiner(byte nilai) {
  for (int b = 0; b < 8; b++) {
    digitalWrite(led[b], bitRead(nilai, b));
  }
}

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < 8; i++) pinMode(led[i], OUTPUT);
}

void loop() {
  for (int n = 0; n <= 255; n++) {
    tampilBiner(n);
    Serial.print(n);
    Serial.print("\t= ");
    for (int b = 7; b >= 0; b--) Serial.print(bitRead(n, b));
    Serial.println();
    delay(300);
  }
}

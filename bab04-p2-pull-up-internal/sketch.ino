// Bab IV - Percobaan 2: INPUT_PULLUP
const int TOMBOL = 2;
const int LED = 13;

void setup() {
  Serial.begin(9600);
  pinMode(TOMBOL, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
}

void loop() {
  bool ditekan = (digitalRead(TOMBOL) == LOW);
  digitalWrite(LED, ditekan ? HIGH : LOW);
  Serial.println(ditekan ? "DITEKAN" : "dilepas");
  delay(100);
}

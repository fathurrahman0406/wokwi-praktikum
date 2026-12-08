// Bab IV - Percobaan 1: Pull-down eksternal
const int TOMBOL = 2;
const int LED = 13;

void setup() {
  Serial.begin(9600);
  pinMode(TOMBOL, INPUT);
  pinMode(LED, OUTPUT);
}

void loop() {
  int status = digitalRead(TOMBOL);
  digitalWrite(LED, status);
  Serial.println(status);
  delay(100);
}

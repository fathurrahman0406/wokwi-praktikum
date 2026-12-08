// Bab I - Percobaan 4: Serial Monitor
int hitung = 0;

void setup() {
  Serial.begin(9600);          // kecepatan 9600 bps
  pinMode(13, OUTPUT);
  Serial.println("Praktikum Bab I dimulai");
}

void loop() {
  hitung = hitung + 1;
  digitalWrite(13, HIGH);
  Serial.print("Kedipan ke-");
  Serial.println(hitung);
  delay(500);
  digitalWrite(13, LOW);
  delay(500);
}

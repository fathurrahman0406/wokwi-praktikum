// Bab IV - Percobaan 3: Efek bouncing
const int TOMBOL = 2;
int sebelumnya = HIGH;
unsigned int hitung = 0;

void setup() {
  Serial.begin(9600);
  pinMode(TOMBOL, INPUT_PULLUP);
}

void loop() {
  int sekarang = digitalRead(TOMBOL);
  if (sebelumnya == HIGH && sekarang == LOW) {
    hitung++;
    Serial.print("Terdeteksi tekanan ke-");
    Serial.println(hitung);
  }
  sebelumnya = sekarang;
}

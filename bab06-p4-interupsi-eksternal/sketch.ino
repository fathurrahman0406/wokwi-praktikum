// Bab VI - Percobaan 4: Interupsi eksternal
const int TOMBOL = 2;
const int LED = 13;
volatile unsigned int hitung = 0;
volatile bool ledStatus = false;
unsigned int hitungLalu = 0;

void isrTombol() {
  hitung++;
  ledStatus = !ledStatus;
  digitalWrite(LED, ledStatus);
}

void setup() {
  Serial.begin(9600);
  pinMode(TOMBOL, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
  attachInterrupt(digitalPinToInterrupt(TOMBOL),
                  isrTombol, FALLING);
}

void loop() {
  noInterrupts();
  unsigned int salinan = hitung;
  interrupts();
  if (salinan != hitungLalu) {
    hitungLalu = salinan;
    Serial.print("Interupsi ke-");
    Serial.println(salinan);
  }
  delay(1000);   // program utama sengaja dibuat lambat
}

// Bab VI - Percobaan 5: Debouncing di dalam ISR
const int TOMBOL = 2;
const int LED = 13;
volatile unsigned int hitung = 0;
volatile bool ledStatus = false;
volatile unsigned long waktuIsrLalu = 0;
unsigned int hitungLalu = 0;

void isrTombol() {
  unsigned long t = millis();
  if (t - waktuIsrLalu > 200) {   // abaikan pantulan
    hitung++;
    ledStatus = !ledStatus;
    digitalWrite(LED, ledStatus);
  }
  waktuIsrLalu = t;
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
  delay(1000);
}

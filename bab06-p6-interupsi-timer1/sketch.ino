// Bab VI - Percobaan 6: Interupsi Timer1 (1 Hz)
volatile bool tanda = false;
volatile unsigned long detik = 0;

ISR(TIMER1_COMPA_vect) {
  digitalWrite(13, !digitalRead(13));
  detik++;
  tanda = true;
}

void setup() {
  Serial.begin(9600);
  pinMode(13, OUTPUT);
  pinMode(12, OUTPUT);
  noInterrupts();
  TCCR1A = 0;
  TCCR1B = 0;
  TCNT1  = 0;
  OCR1A  = 62499;                // 16 MHz / 256 / 1 Hz - 1
  TCCR1B |= (1 << WGM12);        // mode CTC
  TCCR1B |= (1 << CS12);         // prescaler 256
  TIMSK1 |= (1 << OCIE1A);       // aktifkan interupsi
  interrupts();
}

void loop() {
  if (tanda) {
    tanda = false;
    Serial.print("Detik ke-");
    Serial.println(detik);
  }
  digitalWrite(12, HIGH); delay(100);
  digitalWrite(12, LOW);  delay(100);
}

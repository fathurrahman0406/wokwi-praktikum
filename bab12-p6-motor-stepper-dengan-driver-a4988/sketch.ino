// Bab XII - Percobaan 6: Stepper dengan A4988
const int STEP = 3, DIR = 4;
const int LANGKAH_PER_PUTARAN = 200;

void putar(int langkah, bool searahJarum, int jedaUs) {
  digitalWrite(DIR, searahJarum ? HIGH : LOW);
  for (int i = 0; i < langkah; i++) {
    digitalWrite(STEP, HIGH);
    delayMicroseconds(jedaUs);
    digitalWrite(STEP, LOW);
    delayMicroseconds(jedaUs);
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(STEP, OUTPUT);
  pinMode(DIR, OUTPUT);
}

void loop() {
  Serial.println("1 putaran searah jarum jam");
  putar(LANGKAH_PER_PUTARAN, true, 2000);
  delay(1000);
  Serial.println("Setengah putaran berlawanan, lebih cepat");
  putar(LANGKAH_PER_PUTARAN / 2, false, 800);
  delay(1000);
  Serial.println("90 derajat searah jarum jam");
  putar(50, true, 2000);
  delay(1000);
}

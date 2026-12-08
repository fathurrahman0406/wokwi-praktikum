// Bab VI - Percobaan 3: Multitasking tiga LED
struct TugasKedip {
  int pin;
  unsigned long interval;
  unsigned long waktuLalu;
  bool status;
};

TugasKedip tugas[3] = {
  {11, 250, 0, false},
  {12, 500, 0, false},
  {13, 1000, 0, false}
};

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < 3; i++) pinMode(tugas[i].pin, OUTPUT);
}

void loop() {
  unsigned long sekarang = millis();
  for (int i = 0; i < 3; i++) {
    if (sekarang - tugas[i].waktuLalu >= tugas[i].interval) {
      tugas[i].waktuLalu = sekarang;
      tugas[i].status = !tugas[i].status;
      digitalWrite(tugas[i].pin, tugas[i].status);
    }
  }
}

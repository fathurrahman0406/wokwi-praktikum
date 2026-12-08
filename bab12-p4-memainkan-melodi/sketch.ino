// Bab XII - Percobaan 4: Melodi buzzer
const int BUZZER = 8, TOMBOL = 2;
int nada[] = {262, 294, 330, 349, 392, 440, 494, 523};
const char* nama[] = {"do", "re", "mi", "fa",
                      "sol", "la", "si", "do'"};

void mainkan(int i, int durasi) {
  Serial.print(nama[i]); Serial.print(' ');
  tone(BUZZER, nada[i], durasi);
  delay(durasi * 1.3);          // jeda antarnada
}

void setup() {
  Serial.begin(9600);
  pinMode(TOMBOL, INPUT_PULLUP);
}

void loop() {
  if (digitalRead(TOMBOL) == LOW) {
    for (int i = 0; i < 8; i++) mainkan(i, 250);
    for (int i = 7; i >= 0; i--) mainkan(i, 250);
    Serial.println();
  }
}

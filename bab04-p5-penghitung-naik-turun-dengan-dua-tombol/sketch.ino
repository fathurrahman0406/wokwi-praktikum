// Bab IV - Percobaan 5: Penghitung naik-turun
const int BTN_NAIK = 2, BTN_TURUN = 3, BTN_RESET = 4;
int led[4] = {10, 11, 12, 13};
int nilai = 0;

bool ditekan(int pin) {
  if (digitalRead(pin) == LOW) {
    delay(30);                         // debounce sederhana
    if (digitalRead(pin) == LOW) {
      while (digitalRead(pin) == LOW); // tunggu dilepas
      delay(30);
      return true;
    }
  }
  return false;
}

void tampil() {
  for (int b = 0; b < 4; b++)
    digitalWrite(led[b], bitRead(nilai, b));
  Serial.print("Nilai = ");
  Serial.println(nilai);
}

void setup() {
  Serial.begin(9600);
  pinMode(BTN_NAIK, INPUT_PULLUP);
  pinMode(BTN_TURUN, INPUT_PULLUP);
  pinMode(BTN_RESET, INPUT_PULLUP);
  for (int i = 0; i < 4; i++) pinMode(led[i], OUTPUT);
  tampil();
}

void loop() {
  if (ditekan(BTN_NAIK) && nilai < 15) { nilai++; tampil(); }
  if (ditekan(BTN_TURUN) && nilai > 0) { nilai--; tampil(); }
  if (ditekan(BTN_RESET)) { nilai = 0; tampil(); }
}

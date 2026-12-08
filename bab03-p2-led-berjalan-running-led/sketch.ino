// Bab III - Percobaan 2: Running LED
const int N = 8;
int led[N] = {2, 3, 4, 5, 6, 7, 8, 9};
int jeda = 150;

void setup() {
  for (int i = 0; i < N; i++) pinMode(led[i], OUTPUT);
}

void kiriKeKanan() {
  for (int i = 0; i < N; i++) {
    digitalWrite(led[i], HIGH);
    delay(jeda);
    digitalWrite(led[i], LOW);
  }
}

void kananKeKiri() {
  for (int i = N - 1; i >= 0; i--) {
    digitalWrite(led[i], HIGH);
    delay(jeda);
    digitalWrite(led[i], LOW);
  }
}

void dariTengah() {
  for (int i = 0; i < N / 2; i++) {
    digitalWrite(led[3 - i], HIGH);
    digitalWrite(led[4 + i], HIGH);
    delay(jeda);
  }
  for (int i = 0; i < N; i++) digitalWrite(led[i], LOW);
  delay(jeda);
}

void loop() {
  kiriKeKanan();
  kananKeKiri();
  dariTengah();
}

// Bab II - Percobaan 4: Fungsi dan array
const int JUMLAH = 4;
int pinLed[JUMLAH] = {10, 11, 12, 13};

void semuaLed(int status) {
  for (int i = 0; i < JUMLAH; i++) {
    digitalWrite(pinLed[i], status);
  }
}

void kedip(int pin, int kali, int jeda) {
  for (int i = 0; i < kali; i++) {
    digitalWrite(pin, HIGH); delay(jeda);
    digitalWrite(pin, LOW);  delay(jeda);
  }
}

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < JUMLAH; i++) {
    pinMode(pinLed[i], OUTPUT);
  }
}

void loop() {
  for (int i = 0; i < JUMLAH; i++) {
    Serial.print("LED pin ");
    Serial.println(pinLed[i]);
    kedip(pinLed[i], i + 1, 200);
  }
  semuaLed(HIGH);
  delay(1000);
  semuaLed(LOW);
  delay(1000);
}

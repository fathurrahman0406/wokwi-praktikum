// Bab IV - Percobaan 4: Toggle dengan debouncing
const int TOMBOL = 2;
const int LED = 13;
const unsigned long WAKTU_DEBOUNCE = 50;

int kondisiStabil = HIGH;
int bacaanTerakhir = HIGH;
unsigned long waktuBerubah = 0;
bool ledNyala = false;

void setup() {
  Serial.begin(9600);
  pinMode(TOMBOL, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
}

void loop() {
  int bacaan = digitalRead(TOMBOL);
  if (bacaan != bacaanTerakhir) {
    waktuBerubah = millis();     // ada perubahan
  }
  if (millis() - waktuBerubah > WAKTU_DEBOUNCE) {
    if (bacaan != kondisiStabil) {
      kondisiStabil = bacaan;
      if (kondisiStabil == LOW) { // tombol ditekan
        ledNyala = !ledNyala;
        digitalWrite(LED, ledNyala);
        Serial.println(ledNyala ? "LED NYALA" : "LED MATI");
      }
    }
  }
  bacaanTerakhir = bacaan;
}

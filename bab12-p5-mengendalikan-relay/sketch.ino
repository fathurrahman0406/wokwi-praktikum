// Bab XII - Percobaan 5: Relay toggle
const int RELAY = 7, TOMBOL = 2;
bool relayAktif = false;
int lalu = HIGH;

void setup() {
  Serial.begin(9600);
  pinMode(RELAY, OUTPUT);
  pinMode(TOMBOL, INPUT_PULLUP);
}

void loop() {
  int kini = digitalRead(TOMBOL);
  if (lalu == HIGH && kini == LOW) {
    relayAktif = !relayAktif;
    digitalWrite(RELAY, relayAktif);
    Serial.println(relayAktif ? "Relay AKTIF (NO terhubung)"
                              : "Relay MATI (NC terhubung)");
    delay(50);
  }
  lalu = kini;
}

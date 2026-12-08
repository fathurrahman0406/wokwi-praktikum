// Bab IX - Percobaan 4: Lampu otomatis PIR
const int PIR = 2, LAMPU = 13;
const unsigned long LAMA_NYALA = 10000;
unsigned long gerakTerakhir = 0;
bool lampuNyala = false;
int statusLalu = LOW;

void setup() {
  Serial.begin(9600);
  pinMode(PIR, INPUT);
  pinMode(LAMPU, OUTPUT);
}

void loop() {
  int status = digitalRead(PIR);
  if (status == HIGH) {
    gerakTerakhir = millis();
    if (!lampuNyala) {
      lampuNyala = true;
      digitalWrite(LAMPU, HIGH);
      Serial.println("Gerakan terdeteksi, lampu NYALA");
    }
  }
  if (status != statusLalu) {
    Serial.print("Keluaran PIR: ");
    Serial.println(status);
    statusLalu = status;
  }
  if (lampuNyala && millis() - gerakTerakhir >= LAMA_NYALA) {
    lampuNyala = false;
    digitalWrite(LAMPU, LOW);
    Serial.println("Tidak ada gerakan, lampu MATI");
  }
}

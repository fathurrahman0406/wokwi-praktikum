// Bab III - Percobaan 3: Lampu lalu lintas
const int MERAH = 11, KUNING = 12, HIJAU = 13;
int keadaan = 0;   // 0=merah, 1=hijau, 2=kuning

void nyalakan(int m, int k, int h) {
  digitalWrite(MERAH, m);
  digitalWrite(KUNING, k);
  digitalWrite(HIJAU, h);
}

void setup() {
  Serial.begin(9600);
  pinMode(MERAH, OUTPUT);
  pinMode(KUNING, OUTPUT);
  pinMode(HIJAU, OUTPUT);
}

void loop() {
  switch (keadaan) {
    case 0:
      nyalakan(HIGH, LOW, LOW);
      Serial.println("MERAH - berhenti");
      delay(5000);
      keadaan = 1;
      break;
    case 1:
      nyalakan(LOW, LOW, HIGH);
      Serial.println("HIJAU - jalan");
      delay(4000);
      keadaan = 2;
      break;
    case 2:
      nyalakan(LOW, HIGH, LOW);
      Serial.println("KUNING - hati-hati");
      delay(2000);
      keadaan = 0;
      break;
  }
}

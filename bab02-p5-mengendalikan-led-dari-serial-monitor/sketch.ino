// Bab II - Percobaan 5: Perintah dari Serial Monitor
int pinLed[4] = {10, 11, 12, 13};

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < 4; i++) pinMode(pinLed[i], OUTPUT);
  Serial.println("Perintah: 1-4 = toggle LED,");
  Serial.println("a = semua nyala, m = semua mati");
}

void loop() {
  if (Serial.available()) {
    char c = Serial.read();
    switch (c) {
      case '1': case '2': case '3': case '4': {
        int idx = c - '1';
        int st = !digitalRead(pinLed[idx]);
        digitalWrite(pinLed[idx], st);
        Serial.print("LED "); Serial.print(idx + 1);
        Serial.println(st ? " NYALA" : " MATI");
        break;
      }
      case 'a':
        for (int i = 0; i < 4; i++)
          digitalWrite(pinLed[i], HIGH);
        Serial.println("Semua NYALA");
        break;
      case 'm':
        for (int i = 0; i < 4; i++)
          digitalWrite(pinLed[i], LOW);
        Serial.println("Semua MATI");
        break;
      case '\n': case '\r':
        break;               // abaikan karakter Enter
      default:
        Serial.println("Perintah tidak dikenal");
    }
  }
}

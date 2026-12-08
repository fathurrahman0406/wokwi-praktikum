// Bab VII - Percobaan 4: Lampu taman otomatis
const int LAMPU = 9;
const int AMBANG_ADC = 600;  // sesuaikan dari Percobaan 3

void setup() {
  Serial.begin(9600);
  pinMode(LAMPU, OUTPUT);
}

void loop() {
  int adc = analogRead(A0);
  int kecerahan = 0;
  if (adc > AMBANG_ADC) {
    kecerahan = map(adc, AMBANG_ADC, 1023, 50, 255);
    kecerahan = constrain(kecerahan, 0, 255);
  }
  analogWrite(LAMPU, kecerahan);
  Serial.print("ADC=");
  Serial.print(adc);
  Serial.print("  Kecerahan lampu=");
  Serial.println(kecerahan);
  delay(300);
}

// Bab V - Percobaan 1: Membaca potensiometer
const int PIN_POT = A0;

void setup() {
  Serial.begin(9600);
}

void loop() {
  int adc = analogRead(PIN_POT);
  float volt = adc * 5.0 / 1023.0;
  int persen = map(adc, 0, 1023, 0, 100);

  Serial.print("ADC: ");
  Serial.print(adc);
  Serial.print("\tTegangan: ");
  Serial.print(volt, 2);
  Serial.print(" V\tPersen: ");
  Serial.print(persen);
  Serial.println(" %");
  delay(300);
}

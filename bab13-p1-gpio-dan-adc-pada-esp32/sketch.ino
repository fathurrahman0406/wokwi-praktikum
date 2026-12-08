// Bab XIII - Percobaan 1: GPIO dan ADC ESP32
const int LED = 2;
const int POT = 34;     // ADC1, hanya masukan

void setup() {
  Serial.begin(115200);
  pinMode(LED, OUTPUT);
  Serial.println("ESP32 siap!");
  Serial.print("Frekuensi CPU: ");
  Serial.print(getCpuFrequencyMhz());
  Serial.println(" MHz");
  Serial.print("Ukuran int: ");
  Serial.print(sizeof(int));
  Serial.println(" byte");
}

void loop() {
  int adc = analogRead(POT);              // 0-4095
  float volt = adc * 3.3 / 4095.0;
  int pwm = map(adc, 0, 4095, 0, 255);
  analogWrite(LED, pwm);
  Serial.printf("ADC=%4d  V=%.2f  PWM=%3d\n", adc, volt, pwm);
  delay(300);
}

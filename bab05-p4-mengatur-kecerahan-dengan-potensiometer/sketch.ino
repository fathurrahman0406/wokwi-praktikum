// Bab V - Percobaan 4: Dimmer LED
const int LED = 9;
const int POT = A0;

void setup() {
  Serial.begin(9600);
  pinMode(LED, OUTPUT);
}

void loop() {
  int adc = analogRead(POT);
  int pwm = map(adc, 0, 1023, 0, 255);
  analogWrite(LED, pwm);
  float duty = pwm / 255.0 * 100.0;
  Serial.print("ADC=");
  Serial.print(adc);
  Serial.print("  PWM=");
  Serial.print(pwm);
  Serial.print("  Duty=");
  Serial.print(duty, 1);
  Serial.println("%");
  delay(200);
}

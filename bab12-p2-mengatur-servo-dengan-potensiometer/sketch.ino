// Bab XII - Percobaan 2: Servo + potensiometer
#include <Servo.h>
Servo servo;
int sudutLalu = -1;

void setup() {
  Serial.begin(9600);
  servo.attach(9);
}

void loop() {
  int adc = analogRead(A0);
  int sudut = map(adc, 0, 1023, 0, 180);
  servo.write(sudut);
  if (abs(sudut - sudutLalu) >= 2) {
    sudutLalu = sudut;
    Serial.print("ADC="); Serial.print(adc);
    Serial.print("  Sudut="); Serial.println(sudut);
  }
  delay(20);
}

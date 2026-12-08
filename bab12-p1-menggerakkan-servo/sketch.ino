// Bab XII - Percobaan 1: Servo sweep
#include <Servo.h>
Servo servo;

void setup() {
  Serial.begin(9600);
  servo.attach(9);
}

void loop() {
  int sudut[] = {0, 45, 90, 135, 180};
  for (int i = 0; i < 5; i++) {
    servo.write(sudut[i]);
    Serial.print("Sudut: ");
    Serial.println(sudut[i]);
    delay(1000);
  }
  for (int s = 180; s >= 0; s--) {   // kembali perlahan
    servo.write(s);
    delay(10);
  }
}

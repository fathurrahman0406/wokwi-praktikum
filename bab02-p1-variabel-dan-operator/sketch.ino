// Bab II - Percobaan 1: Variabel dan operator
int a = 17;
int b = 5;
float c = 17.0;

void setup() {
  Serial.begin(9600);
  Serial.print("a + b = "); Serial.println(a + b);
  Serial.print("a - b = "); Serial.println(a - b);
  Serial.print("a * b = "); Serial.println(a * b);
  Serial.print("a / b = "); Serial.println(a / b);
  Serial.print("a % b = "); Serial.println(a % b);
  Serial.print("c / b = "); Serial.println(c / b);
  Serial.print("a > b  = "); Serial.println(a > b);
  int besar = 32767;
  besar = besar + 1;
  Serial.print("32767 + 1 = "); Serial.println(besar);
}

void loop() {
}

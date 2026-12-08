// Bab III - Percobaan 1: Source dan sink
const int LED_SOURCE = 8;
const int LED_SINK = 9;

void setup() {
  Serial.begin(9600);
  pinMode(LED_SOURCE, OUTPUT);
  pinMode(LED_SINK, OUTPUT);
}

void loop() {
  digitalWrite(LED_SOURCE, HIGH);
  digitalWrite(LED_SINK, HIGH);
  Serial.println("Kedua pin HIGH");
  delay(1500);
  digitalWrite(LED_SOURCE, LOW);
  digitalWrite(LED_SINK, LOW);
  Serial.println("Kedua pin LOW");
  delay(1500);
}

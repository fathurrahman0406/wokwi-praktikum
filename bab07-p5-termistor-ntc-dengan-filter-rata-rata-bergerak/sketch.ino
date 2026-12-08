// Bab VII - Percobaan 5: NTC + moving average
const float BETA = 3950;
const int N = 10;
float data[N];
int indeks = 0;
bool penuh = false;

float bacaSuhu() {
  int adc = analogRead(A1);
  return 1.0 / (log(1.0 / (1023.0 / adc - 1.0)) / BETA
                + 1.0 / 298.15) - 273.15;
}

void setup() {
  Serial.begin(9600);
}

void loop() {
  float t = bacaSuhu();
  data[indeks] = t;
  indeks = (indeks + 1) % N;
  if (indeks == 0) penuh = true;

  int jumlah = penuh ? N : indeks;
  float total = 0;
  for (int i = 0; i < jumlah; i++) total += data[i];
  float rata = total / jumlah;

  Serial.print("Suhu mentah: ");
  Serial.print(t, 2);
  Serial.print(" C   Rata-rata: ");
  Serial.print(rata, 2);
  Serial.println(" C");
  delay(500);
}

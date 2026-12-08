// Bab XI - Percobaan 4: Membaca keypad
#include <Keypad.h>

const byte BARIS = 4, KOLOM = 4;
char tombol[BARIS][KOLOM] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};
byte pinBaris[BARIS] = {9, 8, 7, 6};
byte pinKolom[KOLOM] = {5, 4, 3, 2};
Keypad keypad = Keypad(makeKeymap(tombol),
                       pinBaris, pinKolom, BARIS, KOLOM);

void setup() {
  Serial.begin(9600);
  Serial.println("Tekan tombol keypad...");
}

void loop() {
  char k = keypad.getKey();
  if (k) {
    Serial.print("Tombol: ");
    Serial.println(k);
  }
}

# Proyek Wokwi – Penuntun Praktikum Mikrokontroler dan Internet of Things

Repositori ini berisi 69 proyek simulasi Wokwi yang menyertai buku ajar
*Penuntun Praktikum Mikrokontroler dan Internet of Things Berbasis Simulator Wokwi*.
Setiap folder mewakili satu percobaan dalam buku dan berisi:

| Berkas | Isi |
|---|---|
| `diagram.json` | Rangkaian: daftar komponen, posisi, dan sambungan kabel |
| `sketch.ino` | Program Arduino untuk percobaan tersebut |
| `libraries.txt` | Daftar pustaka yang dibutuhkan (hanya jika ada) |
| `README.md` | Judul percobaan, subbab buku, papan, dan pustaka |

## Cara membuka proyek di Wokwi

1. Buka [wokwi.com](https://wokwi.com) dan buat proyek baru: pilih **Arduino Uno** untuk Bab I–XII, atau **ESP32** untuk Bab XIII–XV.
2. Buka tab `diagram.json` di editor Wokwi, hapus seluruh isinya, lalu tempelkan isi `diagram.json` dari folder percobaan.
3. Buka tab `sketch.ino`, ganti isinya dengan `sketch.ino` dari folder yang sama.
4. Jika folder memiliki `libraries.txt`, buka **Library Manager** dan tambahkan pustaka yang tercantum, atau buat berkas `libraries.txt` dengan isi yang sama.
5. Klik **Start Simulation**.

Proyek juga dapat dibuka dengan ekstensi Wokwi untuk Visual Studio Code atau PlatformIO menggunakan berkas `diagram.json` yang sama.

## Catatan

- Papan ESP32 menggunakan tipe `wokwi-esp32-devkit-v1`, dengan nama pin `esp:D2`, `esp:D15`, dan seterusnya (D2 = GPIO 2). Nomor GPIO di program sama dengan yang tertulis di buku.
- Sambungan kabel ditentukan oleh nama pin, bukan oleh jalur gambarnya. Jika jalur kabel tampak kurang rapi di editor Wokwi, rangkaian tetap tersambung dengan benar; jalur dapat dirapikan dengan menyeret kabel.
- Pada proyek seven segment dan modul relay, resistor 220 Ω pada segmen dan LED beban tidak dipasang agar rangkaian ringkas. Simulasi tetap berjalan normal; pada perangkat keras asli resistor tersebut wajib dipasang.
- Proyek MQTT (Bab XIV dan XV) memakai topik `usu/praktikum/NIM/...` dan `usu/kelas/NIM/...`. Ganti `NIM` dengan NIM masing-masing agar tidak bertabrakan dengan pengguna lain di broker publik.
- Proyek ThingSpeak (Bab XIV Percobaan 4) membutuhkan Write API Key milik Anda pada konstanta `API_KEY`.
- Percobaan yang tidak memerlukan program (pembuatan akun, menyimpan proyek) dan Bab XIV Percobaan 5 (tugas integrasi) tidak disertakan.

## Daftar proyek

| Folder | Percobaan | Papan | Pustaka |
|---|---|---|---|
| [bab01-p2-program-blink-dengan-led-bawaan](bab01-p2-program-blink-dengan-led-bawaan/) | Bab I – Percobaan 2: Program Blink dengan LED Bawaan | Arduino Uno | – |
| [bab01-p3-menambahkan-led-eksternal](bab01-p3-menambahkan-led-eksternal/) | Bab I – Percobaan 3: Menambahkan LED Eksternal | Arduino Uno | – |
| [bab01-p4-menggunakan-serial-monitor](bab01-p4-menggunakan-serial-monitor/) | Bab I – Percobaan 4: Menggunakan Serial Monitor | Arduino Uno | – |
| [bab02-p1-variabel-dan-operator](bab02-p1-variabel-dan-operator/) | Bab II – Percobaan 1: Variabel dan Operator | Arduino Uno | – |
| [bab02-p2-percabangan-untuk-konversi-nilai](bab02-p2-percabangan-untuk-konversi-nilai/) | Bab II – Percobaan 2: Percabangan untuk Konversi Nilai | Arduino Uno | – |
| [bab02-p3-perulangan-untuk-tabel-perkalian](bab02-p3-perulangan-untuk-tabel-perkalian/) | Bab II – Percobaan 3: Perulangan untuk Tabel Perkalian | Arduino Uno | – |
| [bab02-p4-fungsi-dan-larik-pada-deretan-led](bab02-p4-fungsi-dan-larik-pada-deretan-led/) | Bab II – Percobaan 4: Fungsi dan Larik pada Deretan LED | Arduino Uno | – |
| [bab02-p5-mengendalikan-led-dari-serial-monitor](bab02-p5-mengendalikan-led-dari-serial-monitor/) | Bab II – Percobaan 5: Mengendalikan LED dari Serial Monitor | Arduino Uno | – |
| [bab03-p1-led-konfigurasi-source-dan-sink](bab03-p1-led-konfigurasi-source-dan-sink/) | Bab III – Percobaan 1: LED Konfigurasi Source dan Sink | Arduino Uno | – |
| [bab03-p2-led-berjalan-running-led](bab03-p2-led-berjalan-running-led/) | Bab III – Percobaan 2: LED Berjalan (Running LED) | Arduino Uno | – |
| [bab03-p3-lampu-lalu-lintas-satu-arah](bab03-p3-lampu-lalu-lintas-satu-arah/) | Bab III – Percobaan 3: Lampu Lalu Lintas Satu Arah | Arduino Uno | – |
| [bab03-p4-penghitung-biner-8-bit](bab03-p4-penghitung-biner-8-bit/) | Bab III – Percobaan 4: Penghitung Biner 8 Bit | Arduino Uno | – |
| [bab03-p5-pola-led-dengan-operasi-geser-bit](bab03-p5-pola-led-dengan-operasi-geser-bit/) | Bab III – Percobaan 5: Pola LED dengan Operasi Geser Bit | Arduino Uno | – |
| [bab04-p1-tombol-dengan-resistor-pull-down](bab04-p1-tombol-dengan-resistor-pull-down/) | Bab IV – Percobaan 1: Tombol dengan Resistor Pull-Down | Arduino Uno | – |
| [bab04-p2-pull-up-internal](bab04-p2-pull-up-internal/) | Bab IV – Percobaan 2: Pull-Up Internal | Arduino Uno | – |
| [bab04-p3-mengamati-pantulan-kontak](bab04-p3-mengamati-pantulan-kontak/) | Bab IV – Percobaan 3: Mengamati Pantulan Kontak | Arduino Uno | – |
| [bab04-p4-toggle-led-dengan-debouncing](bab04-p4-toggle-led-dengan-debouncing/) | Bab IV – Percobaan 4: Toggle LED dengan Debouncing | Arduino Uno | – |
| [bab04-p5-penghitung-naik-turun-dengan-dua-tombol](bab04-p5-penghitung-naik-turun-dengan-dua-tombol/) | Bab IV – Percobaan 5: Penghitung Naik-Turun dengan Dua Tombol | Arduino Uno | – |
| [bab04-p6-membaca-dip-switch](bab04-p6-membaca-dip-switch/) | Bab IV – Percobaan 6: Membaca DIP Switch | Arduino Uno | – |
| [bab05-p1-membaca-potensiometer](bab05-p1-membaca-potensiometer/) | Bab V – Percobaan 1: Membaca Potensiometer | Arduino Uno | – |
| [bab05-p2-indikator-level-dengan-deretan-led](bab05-p2-indikator-level-dengan-deretan-led/) | Bab V – Percobaan 2: Indikator Level dengan Deretan LED | Arduino Uno | – |
| [bab05-p3-led-redup-terang-fading](bab05-p3-led-redup-terang-fading/) | Bab V – Percobaan 3: LED Redup-Terang (Fading) | Arduino Uno | – |
| [bab05-p4-mengatur-kecerahan-dengan-potensiometer](bab05-p4-mengatur-kecerahan-dengan-potensiometer/) | Bab V – Percobaan 4: Mengatur Kecerahan dengan Potensiometer | Arduino Uno | – |
| [bab05-p5-led-rgb-dengan-tiga-potensiometer](bab05-p5-led-rgb-dengan-tiga-potensiometer/) | Bab V – Percobaan 5: LED RGB dengan Tiga Potensiometer | Arduino Uno | – |
| [bab05-p6-siklus-warna-otomatis](bab05-p6-siklus-warna-otomatis/) | Bab V – Percobaan 6: Siklus Warna Otomatis | Arduino Uno | – |
| [bab06-p1-masalah-pada-delay](bab06-p1-masalah-pada-delay/) | Bab VI – Percobaan 1: Masalah pada delay() | Arduino Uno | – |
| [bab06-p2-blink-without-delay](bab06-p2-blink-without-delay/) | Bab VI – Percobaan 2: Blink Without Delay | Arduino Uno | – |
| [bab06-p3-tiga-led-dengan-interval-berbeda](bab06-p3-tiga-led-dengan-interval-berbeda/) | Bab VI – Percobaan 3: Tiga LED dengan Interval Berbeda | Arduino Uno | – |
| [bab06-p4-interupsi-eksternal](bab06-p4-interupsi-eksternal/) | Bab VI – Percobaan 4: Interupsi Eksternal | Arduino Uno | – |
| [bab06-p5-debouncing-di-dalam-isr](bab06-p5-debouncing-di-dalam-isr/) | Bab VI – Percobaan 5: Debouncing di Dalam ISR | Arduino Uno | – |
| [bab06-p6-interupsi-timer1](bab06-p6-interupsi-timer1/) | Bab VI – Percobaan 6: Interupsi Timer1 | Arduino Uno | – |
| [bab07-p1-membaca-sensor-dht22](bab07-p1-membaca-sensor-dht22/) | Bab VII – Percobaan 1: Membaca Sensor DHT22 | Arduino Uno | DHT sensor library, Adafruit Unified Sensor |
| [bab07-p2-indikator-suhu-dengan-led-dan-buzzer](bab07-p2-indikator-suhu-dengan-led-dan-buzzer/) | Bab VII – Percobaan 2: Indikator Suhu dengan LED dan Buzzer | Arduino Uno | DHT sensor library, Adafruit Unified Sensor |
| [bab07-p3-sensor-cahaya-dan-konversi-lux](bab07-p3-sensor-cahaya-dan-konversi-lux/) | Bab VII – Percobaan 3: Sensor Cahaya dan Konversi Lux | Arduino Uno | – |
| [bab07-p4-lampu-taman-otomatis](bab07-p4-lampu-taman-otomatis/) | Bab VII – Percobaan 4: Lampu Taman Otomatis | Arduino Uno | – |
| [bab07-p5-termistor-ntc-dengan-filter-rata-rata-bergerak](bab07-p5-termistor-ntc-dengan-filter-rata-rata-bergerak/) | Bab VII – Percobaan 5: Termistor NTC dengan Filter Rata-Rata Bergerak | Arduino Uno | – |
| [bab08-uts-pemantau-ruang-server](bab08-uts-pemantau-ruang-server/) | Bab VIII – UTS: Contoh Penyelesaian Pemantau Ruang Server | Arduino Uno | DHT sensor library, Adafruit Unified Sensor |
| [bab09-p1-mengukur-jarak-dengan-hc-sr04](bab09-p1-mengukur-jarak-dengan-hc-sr04/) | Bab IX – Percobaan 1: Mengukur Jarak dengan HC-SR04 | Arduino Uno | – |
| [bab09-p2-alarm-parkir-mobil](bab09-p2-alarm-parkir-mobil/) | Bab IX – Percobaan 2: Alarm Parkir Mobil | Arduino Uno | – |
| [bab09-p3-kompensasi-suhu](bab09-p3-kompensasi-suhu/) | Bab IX – Percobaan 3: Kompensasi Suhu | Arduino Uno | DHT sensor library, Adafruit Unified Sensor |
| [bab09-p4-lampu-otomatis-dengan-sensor-pir](bab09-p4-lampu-otomatis-dengan-sensor-pir/) | Bab IX – Percobaan 4: Lampu Otomatis dengan Sensor PIR | Arduino Uno | – |
| [bab09-p5-sistem-keamanan-sederhana](bab09-p5-sistem-keamanan-sederhana/) | Bab IX – Percobaan 5: Sistem Keamanan Sederhana | Arduino Uno | – |
| [bab10-p1-pemindai-alamat-i2c](bab10-p1-pemindai-alamat-i2c/) | Bab X – Percobaan 1: Pemindai Alamat I2C | Arduino Uno | – |
| [bab10-p2-menampilkan-teks-pada-lcd](bab10-p2-menampilkan-teks-pada-lcd/) | Bab X – Percobaan 2: Menampilkan Teks pada LCD | Arduino Uno | LiquidCrystal I2C |
| [bab10-p3-karakter-khusus-dan-teks-berjalan](bab10-p3-karakter-khusus-dan-teks-berjalan/) | Bab X – Percobaan 3: Karakter Khusus dan Teks Berjalan | Arduino Uno | LiquidCrystal I2C |
| [bab10-p4-termometer-digital-pada-lcd](bab10-p4-termometer-digital-pada-lcd/) | Bab X – Percobaan 4: Termometer Digital pada LCD | Arduino Uno | LiquidCrystal I2C, DHT sensor library, Adafruit Unified Sensor |
| [bab10-p5-teks-dan-bentuk-pada-oled](bab10-p5-teks-dan-bentuk-pada-oled/) | Bab X – Percobaan 5: Teks dan Bentuk pada OLED | Arduino Uno | Adafruit GFX Library, Adafruit SSD1306 |
| [bab10-p6-grafik-data-potensiometer-pada-oled](bab10-p6-grafik-data-potensiometer-pada-oled/) | Bab X – Percobaan 6: Grafik Data Potensiometer pada OLED | Arduino Uno | Adafruit GFX Library, Adafruit SSD1306 |
| [bab11-p1-seven-segment-satu-digit](bab11-p1-seven-segment-satu-digit/) | Bab XI – Percobaan 1: Seven Segment Satu Digit | Arduino Uno | – |
| [bab11-p2-multipleks-empat-digit](bab11-p2-multipleks-empat-digit/) | Bab XI – Percobaan 2: Multipleks Empat Digit | Arduino Uno | – |
| [bab11-p3-jam-digital-dengan-tm1637](bab11-p3-jam-digital-dengan-tm1637/) | Bab XI – Percobaan 3: Jam Digital dengan TM1637 | Arduino Uno | TM1637 |
| [bab11-p4-membaca-keypad-4x4](bab11-p4-membaca-keypad-4x4/) | Bab XI – Percobaan 4: Membaca Keypad 4×4 | Arduino Uno | Keypad |
| [bab11-p5-kunci-pintu-berpassword](bab11-p5-kunci-pintu-berpassword/) | Bab XI – Percobaan 5: Kunci Pintu Berpassword | Arduino Uno | Keypad, LiquidCrystal I2C |
| [bab12-p1-menggerakkan-servo](bab12-p1-menggerakkan-servo/) | Bab XII – Percobaan 1: Menggerakkan Servo | Arduino Uno | Servo |
| [bab12-p2-mengatur-servo-dengan-potensiometer](bab12-p2-mengatur-servo-dengan-potensiometer/) | Bab XII – Percobaan 2: Mengatur Servo dengan Potensiometer | Arduino Uno | Servo |
| [bab12-p3-palang-pintu-otomatis](bab12-p3-palang-pintu-otomatis/) | Bab XII – Percobaan 3: Palang Pintu Otomatis | Arduino Uno | Servo |
| [bab12-p4-memainkan-melodi](bab12-p4-memainkan-melodi/) | Bab XII – Percobaan 4: Memainkan Melodi | Arduino Uno | – |
| [bab12-p5-mengendalikan-relay](bab12-p5-mengendalikan-relay/) | Bab XII – Percobaan 5: Mengendalikan Relay | Arduino Uno | – |
| [bab12-p6-motor-stepper-dengan-driver-a4988](bab12-p6-motor-stepper-dengan-driver-a4988/) | Bab XII – Percobaan 6: Motor Stepper dengan Driver A4988 | Arduino Uno | – |
| [bab13-p1-gpio-dan-adc-pada-esp32](bab13-p1-gpio-dan-adc-pada-esp32/) | Bab XIII – Percobaan 1: GPIO dan ADC pada ESP32 | ESP32 | – |
| [bab13-p2-menghubungkan-ke-wifi](bab13-p2-menghubungkan-ke-wifi/) | Bab XIII – Percobaan 2: Menghubungkan ke WiFi | ESP32 | – |
| [bab13-p3-jam-internet-dengan-ntp](bab13-p3-jam-internet-dengan-ntp/) | Bab XIII – Percobaan 3: Jam Internet dengan NTP | ESP32 | LiquidCrystal I2C |
| [bab13-p4-mengambil-data-cuaca-dari-internet](bab13-p4-mengambil-data-cuaca-dari-internet/) | Bab XIII – Percobaan 4: Mengambil Data Cuaca dari Internet | ESP32 | ArduinoJson |
| [bab13-p5-server-web-pengendali-led](bab13-p5-server-web-pengendali-led/) | Bab XIII – Percobaan 5: Server Web Pengendali LED | ESP32 | – |
| [bab14-p1-mengirim-data-sensor-ke-broker-mqtt](bab14-p1-mengirim-data-sensor-ke-broker-mqtt/) | Bab XIV – Percobaan 1: Mengirim Data Sensor ke Broker MQTT | ESP32 | PubSubClient, DHT sensor library, Adafruit Unified Sensor |
| [bab14-p2-mengendalikan-led-melalui-mqtt](bab14-p2-mengendalikan-led-melalui-mqtt/) | Bab XIV – Percobaan 2: Mengendalikan LED melalui MQTT | ESP32 | PubSubClient, DHT sensor library, Adafruit Unified Sensor |
| [bab14-p3-pesan-json-dan-last-will](bab14-p3-pesan-json-dan-last-will/) | Bab XIV – Percobaan 3: Pesan JSON dan Last Will | ESP32 | PubSubClient, DHT sensor library, Adafruit Unified Sensor, ArduinoJson |
| [bab14-p4-mengirim-data-ke-thingspeak](bab14-p4-mengirim-data-ke-thingspeak/) | Bab XIV – Percobaan 4: Mengirim Data ke ThingSpeak | ESP32 | DHT sensor library, Adafruit Unified Sensor |
| [bab15-proyek-pemantau-ruang-kelas](bab15-proyek-pemantau-ruang-kelas/) | Bab XV – Contoh Proyek: Pemantau Kualitas Ruang Kelas | ESP32 | PubSubClient, ArduinoJson, DHT sensor library, Adafruit Unified Sensor, Adafruit GFX Library, Adafruit SSD1306 |

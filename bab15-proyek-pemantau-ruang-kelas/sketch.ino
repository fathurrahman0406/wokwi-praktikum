// Proyek contoh: Pemantau kualitas ruang kelas (ESP32)
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ---------- konfigurasi ----------
const char* BROKER = "broker.hivemq.com";
const String TOPIK = "usu/kelas/NIM/";
const int PIN_DHT = 15, PIN_LDR = 34, PIN_KIPAS = 4;
const int PIN_LAMPU = 18, PIN_TOMBOL = 13;

DHT dht(PIN_DHT, DHT22);
Adafruit_SSD1306 oled(128, 64, &Wire, -1);
WiFiClient wifiKlien;
PubSubClient mqtt(wifiKlien);

// ---------- status sistem ----------
float suhu = NAN, lembap = NAN, lux = 0;
float ambang = 30.0;
bool modeAuto = true, kipas = false;
int lampu = 0;
unsigned long tDht = 0, tLdr = 0, tOled = 0;
unsigned long tMqtt = 0, tSambung = 0;
int tombolLalu = HIGH;

// ---------- sensor ----------
void bacaDht() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (!isnan(t) && !isnan(h)) { suhu = t; lembap = h; }
}

void bacaLdr() {
  int adc = analogRead(PIN_LDR);          // 0-4095
  float v = adc / 4095.0 * 3.3;
  if (v >= 3.29) { lux = 0; return; }
  float r = 2000.0 * v / (1.0 - v / 3.3);
  lux = pow(50e3 * pow(10, 0.7) / r, 1.0 / 0.7);
}

// ---------- kendali ----------
void kendaliOtomatis() {
  if (!modeAuto || isnan(suhu)) return;
  if (suhu >= ambang) kipas = true;
  else if (suhu < ambang - 1.0) kipas = false;   // histeresis
  if (lux < 200) lampu = map(constrain(lux, 0, 200),
                             0, 200, 255, 40);
  else lampu = 0;
}

void terapkanKeluaran() {
  digitalWrite(PIN_KIPAS, kipas);
  analogWrite(PIN_LAMPU, lampu);
}

void periksaTombol() {
  int kini = digitalRead(PIN_TOMBOL);
  if (tombolLalu == HIGH && kini == LOW) modeAuto = !modeAuto;
  tombolLalu = kini;
}

// ---------- tampilan ----------
void perbaruiOled() {
  oled.clearDisplay();
  oled.setTextSize(1);
  oled.setCursor(0, 0);
  oled.printf("Suhu : %.1f C\n", suhu);
  oled.printf("RH   : %.1f %%\n", lembap);
  oled.printf("Cahaya: %.0f lux\n", lux);
  oled.printf("Kipas: %s  Lampu:%d\n", kipas ? "ON" : "OFF",
              lampu);
  oled.printf("Mode : %s (%.0fC)\n",
              modeAuto ? "AUTO" : "MANUAL", ambang);
  oled.print(mqtt.connected() ? "MQTT: online"
                              : "MQTT: offline");
  oled.display();
}

// ---------- MQTT ----------
void terimaPesan(char* topik, byte* isi, unsigned int n) {
  String p;
  for (unsigned int i = 0; i < n; i++) p += (char)isi[i];
  String t = String(topik).substring(TOPIK.length());
  if (t == "mode") modeAuto = (p == "AUTO");
  else if (t == "ambang") ambang = p.toFloat();
  else if (!modeAuto && t == "kipas") kipas = (p == "ON");
  else if (!modeAuto && t == "lampu")
    lampu = constrain(p.toInt(), 0, 255);
}

void sambungMqtt() {
  if (mqtt.connected() || millis() - tSambung < 5000) return;
  tSambung = millis();                    // coba tiap 5 s
  String id = "kelas-" + String(random(0xffff), HEX);
  String st = TOPIK + "status";
  if (mqtt.connect(id.c_str(), st.c_str(), 0, true,
                   "offline")) {
    mqtt.publish(st.c_str(), "online", true);
    mqtt.subscribe((TOPIK + "#").c_str());
  }
}

void kirimData() {
  JsonDocument d;
  d["suhu"] = suhu; d["rh"] = lembap; d["lux"] = (int)lux;
  d["kipas"] = kipas; d["lampu"] = lampu;
  d["mode"] = modeAuto ? "AUTO" : "MANUAL";
  char buf[160];
  serializeJson(d, buf);
  mqtt.publish((TOPIK + "data").c_str(), buf);
}

// ---------- program utama ----------
void setup() {
  Serial.begin(115200);
  pinMode(PIN_KIPAS, OUTPUT);
  pinMode(PIN_LAMPU, OUTPUT);
  pinMode(PIN_TOMBOL, INPUT_PULLUP);
  dht.begin();
  oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  oled.setTextColor(SSD1306_WHITE);
  WiFi.begin("Wokwi-GUEST", "", 6);       // tidak menunggu
  mqtt.setServer(BROKER, 1883);
  mqtt.setCallback(terimaPesan);
}

void loop() {
  unsigned long now = millis();
  if (now - tDht >= 2000) { tDht = now; bacaDht(); }
  if (now - tLdr >= 1000) { tLdr = now; bacaLdr(); }
  periksaTombol();
  kendaliOtomatis();
  terapkanKeluaran();
  if (now - tOled >= 500) { tOled = now; perbaruiOled(); }
  if (WiFi.status() == WL_CONNECTED) {
    sambungMqtt();
    mqtt.loop();
    if (mqtt.connected() && now - tMqtt >= 5000) {
      tMqtt = now;
      kirimData();
    }
  }
}

// Bab XIII - Percobaan 5: Web server LED
#include <WiFi.h>
#include <WebServer.h>

WebServer server(80);
const int pinLed[3] = {18, 19, 23};
bool status[3] = {false, false, false};

String halaman() {
  String h = "<!DOCTYPE html><html><head>"
    "<meta name='viewport' content='width=device-width'>"
    "<title>ESP32 LED</title></head><body>"
    "<h2>Kendali LED ESP32</h2>";
  for (int i = 0; i < 3; i++) {
    h += "<p>LED " + String(i + 1) + ": ";
    h += status[i] ? "<b>NYALA</b>" : "MATI";
    h += " <a href='/toggle?led=" + String(i) +
         "'><button>Ubah</button></a></p>";
  }
  h += "</body></html>";
  return h;
}

void tanganiAkar() {
  server.send(200, "text/html", halaman());
}

void tanganiToggle() {
  if (server.hasArg("led")) {
    int i = server.arg("led").toInt();
    if (i >= 0 && i < 3) {
      status[i] = !status[i];
      digitalWrite(pinLed[i], status[i]);
      Serial.printf("LED %d -> %s\n", i + 1,
                    status[i] ? "NYALA" : "MATI");
    }
  }
  server.sendHeader("Location", "/");
  server.send(303);
}

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 3; i++) pinMode(pinLed[i], OUTPUT);
  WiFi.begin("Wokwi-GUEST", "", 6);
  while (WiFi.status() != WL_CONNECTED) delay(250);
  Serial.print("Server web di http://");
  Serial.println(WiFi.localIP());
  server.on("/", tanganiAkar);
  server.on("/toggle", tanganiToggle);
  server.begin();
}

void loop() {
  server.handleClient();
}

#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>

const char* ssid = "Redmi 10";
const char* pass = "Mai Nahi Bataunga";
const char* token = "Mai Nahi Bataunga";
const int BZ = D1;
long lastID = 0;

const char* m[] = {".-","-...","-.-.","-..",".","..-.","--.","....","..",".---","-.-",".-..","--","-.","---",".--.","--.-",".-.","...","-","..-","...-",".--","-..-","-.--","--.."};

void b(int d) { digitalWrite(BZ, 1); delay(d); digitalWrite(BZ, 0); delay(100); }

void play(String s) {
  for (char c : s) {
    c = toupper(c);
    if (c >= 'A' && c <= 'Z') {
      const char* code = m[c - 'A'];
      while (*code) { b(*code++ == '.' ? 150 : 400); }
      delay(200);
    } else if (c == ' ') delay(400);
  }
}

void setup() {
  Serial.begin(115200); // We need this to see where it fails
  pinMode(BZ, OUTPUT);
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println("\nConnected.");
}

void loop() {
  WiFiClientSecure client;
  client.setInsecure();

  if (client.connect("api.telegram.org", 443)) {
    String url = "/bot" + String(token) + "/getUpdates?offset=" + String(lastID + 1) + "&limit=1";
    client.print(String("GET ") + url + " HTTP/1.1\r\nHost: api.telegram.org\r\nConnection: close\r\n\r\n");

    if (client.find("\"update_id\":")) {
      lastID = client.readStringUntil(',').toInt();
      if (client.find("\"text\":\"")) {
        String msg = client.readStringUntil('\"');
        Serial.println("Message received: " + msg);
        play(msg);
      }
    }
  }
  delay(3000);
}

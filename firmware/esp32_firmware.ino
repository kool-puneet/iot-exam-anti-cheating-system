#include <WiFi.h>
#include <WebServer.h>
#include "secrets.h"  // Create this file from secrets.example.h; never commit credentials.

#define IR_PIN    19
#define TRIG_PIN  5
#define ECHO_PIN  18

WebServer server(80);

long readUltrasonicCM() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000); // timeout 30ms (~5m)
  if (duration == 0) return 200; // no echo received - treat as far
  long cm = duration * 0.0343 / 2;
  if (cm < 2) cm = 2;
  if (cm > 200) cm = 200;
  return cm;
}

void handleData() {
  int rawIR = digitalRead(IR_PIN);
  int ir = (rawIR == LOW) ? 1 : 0;  // active-LOW module; flip if reversed
  long ultra = readUltrasonicCM();

  String json = "{\"pir\":0,\"ultra\":" + String(ultra) +
                ",\"ir\":" + String(ir) + "}";
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.send(200, "application/json", json);
}

void setup() {
  pinMode(IR_PIN, INPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);

  Serial.begin(115200);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500); Serial.print(".");
  }
  Serial.println();
  Serial.print("Connected! IP address: ");
  Serial.println(WiFi.localIP());

  server.on("/data", handleData);
  server.begin();
  Serial.println("Server running on port 80");
}

void loop() {
  server.handleClient();
}
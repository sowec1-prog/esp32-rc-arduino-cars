#include <WiFi.h>
#include <DNSServer.h>
#include "Settings.h" // Importuj nový soubor
#include "Motors.h"
#include "WebServerHandler.h"

// Použití definic ze Settings.h
CarMotors myMotors(IN1, IN2, IN3, IN4, ENA, ENB); 
WebServer server(80);
DNSServer dnsServer;


void setup() {
  Serial.begin(115200);
  myMotors.begin();
  
  WiFi.softAP(AP_SSID, AP_PASS);
  dnsServer.start(53, "*", WiFi.softAPIP());

  setupServer(server, myMotors);
  server.begin();
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
}

void loop() {
  dnsServer.processNextRequest();
  server.handleClient();
}
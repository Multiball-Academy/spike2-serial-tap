/*
 * SPIKE 2 Serial Monitor via Telnet
 * 
 * Reads debug serial from Stern SPIKE 2 CPU (CN2 port) and streams
 * it over WiFi via telnet. Connect to the ESP32's IP on port 23.
 * 
 * Hardware: ESP32-S3 DevKit
 * Tested on: Stern Jurassic Park (SPIKE 2)
 * 
 * Wiring (CN2 to ESP32):
 *   Pin 1 (TX) -> GPIO16 (RX)
 *   Pin 2 (RX) -> GPIO17 (TX)  
 *   Pin 3 (GND) -> GND
 * 
 * GitHub: https://github.com/Multiball-Academy/spike2-serial-tap
 */

#include <WiFi.h>
#include "credentials.h"  // WiFi credentials (copy credentials.h.example)

// Pin configuration
#define SPIKE_RX 16       // ESP32 RX pin <- CN2 TX (Pin 1)
#define SPIKE_TX 17       // ESP32 TX pin -> CN2 RX (Pin 2)
#define SPIKE_BAUD 115200

// Telnet server
WiFiServer telnetServer(23);
WiFiClient telnetClient;

// Stats
unsigned long bytesReceived = 0;
unsigned long lastActivity = 0;

void setup() {
  Serial.begin(115200);
  delay(2000);  // Time for serial monitor to connect
  
  Serial.println("\n\n================================");
  Serial.println("  SPIKE 2 Serial Monitor v1.0");
  Serial.println("================================\n");
  
  // Initialize SPIKE serial connection
  Serial2.begin(SPIKE_BAUD, SERIAL_8N1, SPIKE_RX, SPIKE_TX);
  Serial.printf("Serial2 ready (RX=%d, TX=%d, %d baud)\n", SPIKE_RX, SPIKE_TX, SPIKE_BAUD);
  
  // Connect to WiFi
  Serial.printf("\nConnecting to WiFi: %s\n", WIFI_SSID);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 40) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  Serial.println();
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n*** WiFi CONNECTED! ***");
    Serial.printf("IP Address: %s\n", WiFi.localIP().toString().c_str());
    Serial.printf("Signal: %d dBm\n", WiFi.RSSI());
    Serial.printf("\n>>> telnet %s 23 <<<\n\n", WiFi.localIP().toString().c_str());
  } else {
    Serial.println("\n*** WiFi FAILED ***");
    Serial.printf("Status: %d (1=SSID not found, 4=Connect failed)\n", WiFi.status());
    Serial.println("Check credentials.h or router 2.4GHz band");
  }
  
  // Start telnet server
  telnetServer.begin();
  telnetServer.setNoDelay(true);
  Serial.println("Telnet server listening on port 23");
}

void loop() {
  // Accept new telnet connections
  if (telnetServer.hasClient()) {
    if (telnetClient && telnetClient.connected()) {
      telnetServer.available().stop();  // Reject if already connected
    } else {
      telnetClient = telnetServer.available();
      telnetClient.println("=== SPIKE 2 Serial Monitor ===");
      telnetClient.printf("Connected to %s\n", WiFi.localIP().toString().c_str());
      telnetClient.println("Commands: s=status, q=quit");
      telnetClient.println("Listening for serial data...\n");
      Serial.println("Telnet client connected!");
    }
  }
  
  // Forward SPIKE serial data
  while (Serial2.available()) {
    char c = Serial2.read();
    bytesReceived++;
    lastActivity = millis();
    
    if (telnetClient && telnetClient.connected()) {
      telnetClient.write(c);
    }
    Serial.write(c);  // Echo to USB serial too
  }
  
  // Handle telnet commands
  while (telnetClient && telnetClient.available()) {
    char c = telnetClient.read();
    
    if (c == 's' || c == 'S') {
      telnetClient.println("\n--- Status ---");
      telnetClient.printf("IP: %s\n", WiFi.localIP().toString().c_str());
      telnetClient.printf("RSSI: %d dBm\n", WiFi.RSSI());
      telnetClient.printf("Uptime: %lu sec\n", millis() / 1000);
      telnetClient.printf("Bytes received: %lu\n", bytesReceived);
      if (lastActivity > 0) {
        telnetClient.printf("Last data: %lu sec ago\n", (millis() - lastActivity) / 1000);
      }
      telnetClient.println("--------------\n");
    }
    
    if (c == 'q' || c == 'Q') {
      telnetClient.println("Goodbye!");
      telnetClient.stop();
      Serial.println("Telnet client disconnected");
    }
  }
  
  delay(1);
}

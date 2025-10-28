/*
Code Name: ESP32 WiFi Control Car - FULL SPEED DIRECTION ONLY
App: ESP8266 WiFi Robot Car (Play Store)
IP: 192.168.4.1

NOTE: ENA and ENB pins are assumed to be connected directly to VCC (5V)
via hardware jumpers, bypassing the need for PWM speed control.
The car will run at full speed whenever a direction is commanded.
*/

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

// Motor Driver Pins (ENA and ENB removed as they are hardwired)
// Motor A (Left) - Pins 14, 12
#define IN_1 14
#define IN_2 12
// Motor B (Right) - Pins 25, 33
#define IN_3 25
#define IN_4 33

// Variables
String command;
const char* ssid = "ESP32-Car";
WebServer server(80);


void HTTP_handleRoot() {
  if (server.hasArg("State")) {
    Serial.println(server.arg("State"));
  }
  server.send(200, "text/html", "");
}

// --- Movement Functions (Full Speed) ---

void goAhead() {
  // Motor A (Left) Forward - POLARITY REVERSED to match symmetrical rotation
  digitalWrite(IN_1, HIGH);
  digitalWrite(IN_2, LOW);
  // Motor B (Right) Forward
  digitalWrite(IN_3, HIGH);
  digitalWrite(IN_4, LOW);
}

void goBack() {
  // Motor A (Left) Backward - POLARITY REVERSED to match symmetrical rotation
  digitalWrite(IN_1, LOW);
  digitalWrite(IN_2, HIGH);
  // Motor B (Right) Backward
  digitalWrite(IN_3, LOW);
  digitalWrite(IN_4, HIGH);
}

void goRight() {
  // Pivot Right: Motor A (Left) Backward (Reversed Polarity), Motor B (Right) Forward
  digitalWrite(IN_1, LOW);
  digitalWrite(IN_2, HIGH);
  digitalWrite(IN_3, HIGH);
  digitalWrite(IN_4, LOW);
}

void goLeft() {
  // Pivot Left: Motor A (Left) Forward (Reversed Polarity), Motor B (Right) Backward
  digitalWrite(IN_1, HIGH);
  digitalWrite(IN_2, LOW);
  digitalWrite(IN_3, LOW);
  digitalWrite(IN_4, HIGH);
}

// --- Diagonal/Assisted Turns (Coast Turn Logic) ---

void goAheadRight() {
  // Turn Right (Forward): Motor A (Left) Forward (Reversed Polarity), Motor B (Right) Stop
  digitalWrite(IN_1, HIGH);
  digitalWrite(IN_2, LOW); // Left FWD
  digitalWrite(IN_3, LOW);
  digitalWrite(IN_4, LOW); // Right STOP
}

void goAheadLeft() {
  // Turn Left (Forward): Motor A (Left) Stop, Motor B (Right) Forward
  digitalWrite(IN_1, LOW);
  digitalWrite(IN_2, LOW); // Left STOP
  digitalWrite(IN_3, LOW);
  digitalWrite(IN_4, HIGH); // Right FWD
}

void goBackRight() {
  // Turn Right (Backward): Motor A (Left) Backward (Reversed Polarity), Motor B (Right) Stop
  digitalWrite(IN_1, LOW);
  digitalWrite(IN_2, HIGH); // Left BWD
  digitalWrite(IN_3, LOW);
  digitalWrite(IN_4, LOW); // Right STOP
}

void goBackLeft() {
  // Turn Left (Backward): Motor A (Left) Stop, Motor B (Right) Backward
  digitalWrite(IN_1, LOW);
  digitalWrite(IN_2, LOW); // Left STOP
  digitalWrite(IN_3, HIGH);
  digitalWrite(IN_4, LOW); // Right BWD
}

void stopRobot() {
  // All direction pins LOW to stop both motors
  digitalWrite(IN_1, LOW);
  digitalWrite(IN_2, LOW);
  digitalWrite(IN_3, LOW);
  digitalWrite(IN_4, LOW);
}

void setup() {
  Serial.begin(115200);

  // Initialize direction pins as outputs
  pinMode(IN_1, OUTPUT);
  pinMode(IN_2, OUTPUT);
  pinMode(IN_3, OUTPUT);
  pinMode(IN_4, OUTPUT);

  // NOTE: PWM setup (ledcAttach) is removed as ENA/ENB are hardwired

  // Configure ESP32 as an Access Point (AP)
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid);
  IPAddress IP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(IP);

  // Setup web server routes
  server.on("/", HTTP_handleRoot);
  server.onNotFound(HTTP_handleRoot);
  server.begin();
  Serial.println("HTTP server started.");
}

void loop() {
  server.handleClient();

  // Get the state/command from the query parameter
  command = server.arg("State");

  if (command.length() > 0) {
    if (command == "F") goAhead();
    else if (command == "B") goBack();
    else if (command == "L") goLeft();
    else if (command == "R") goRight();
    // Diagonal/Assisted Turns (Coast logic applied)
   /*else if (command == "I") goAheadRight();
    else if (command == "G") goAheadLeft();
    else if (command == "J") goBackRight();
    else if (command == "H") goBackLeft();*/
    else if (command == "S") stopRobot();
  }
}

#include <WiFi.h>
#include <ESP32Servo.h>
#include <WebServer.h>
#include <ArduinoJson.h>

WebServer Server(80);

const char ssid[] = "esp32_daus";
const char pass[] = "12345678";

Servo servo0;
Servo servo1;
Servo servo2;

const int servo0Pin = 2;
const int servo1Pin = 23;
const int servo2Pin = 22;

int indicator = 0;

void setup() {
  // put your setup code here, to run once:

  Serial.begin(115200);

  WiFi.softAP(ssid, pass);

  servo0.attach(servo0Pin);
  servo1.attach(servo1Pin);
  servo2.attach(servo2Pin);

  Serial.println("WiFi AP started");
  Serial.print("ESP32 IP Address: ");
  Serial.println(WiFi.softAPIP());

  indicator = 1;

  Server.on("/servo360", HTTP_OPTIONS, []() {
    Server.sendHeader("Access-Control-Allow-Origin", "*");
    Server.sendHeader("Access-Control-Allow-Methods", "POST, OPTIONS");
    Server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
    Server.send(204); // No Content
  });

  Server.on("/servo1", HTTP_OPTIONS, []() {
    Server.sendHeader("Access-Control-Allow-Origin", "*");
    Server.sendHeader("Access-Control-Allow-Methods", "POST, OPTIONS");
    Server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
    Server.send(204); // No Contents
  });

  Server.on("/servo2", HTTP_OPTIONS, []() {
    Server.sendHeader("Access-Control-Allow-Origin", "*");
    Server.sendHeader("Access-Control-Allow-Methods", "POST, OPTIONS");
    Server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
    Server.send(204); // No Content
  });

  Server.begin();
  Server.on("/indicator", HTTP_POST, setIndicator);
  Server.on("/indicator", HTTP_GET, getIndicator);

  Server.on("/servo1", HTTP_POST, setServo1);

  Server.on("/servo2", HTTP_POST, setServo2);

  Server.on("/servo360", HTTP_POST, setServo360);
  
  Serial.println("server started");
}

void loop() {
  // put your main code here, to run repeatedly:
  Server.handleClient();
}

void setIndicator(){
  Serial.println("Konek bos ke HTML dan harusnya udah ijo disono");
  Server.sendHeader("Access-Control-Allow-Origin", "*");
  Server.send(200, "text/plain", String(indicator));
}

void getIndicator(){
  Server.sendHeader("Access-Control-Allow-Origin", "*");
  Server.send(200, "text/plain", String(indicator));
}

void setServo1(){
  String json = Server.arg("plain");

  StaticJsonDocument<200> doc;
  DeserializationError error = deserializeJson(doc, json);

  int x = doc["value"];
  Serial.print("Servo 1 : ");
  Serial.println(x);

  servo1.write(x);

  Server.sendHeader("Access-Control-Allow-Origin", "*");
  Server.send(200, "application/json", "{\"status\":\"OK\"}");
}


void setServo360(){
    String json = Server.arg("plain"); // Membaca JSON dari POST

    // Deklarasikan JSON Document dengan ukuran buffer
    StaticJsonDocument<200> doc;
    DeserializationError error = deserializeJson(doc, json);

    int x = doc["value"]; // Ambil nilai x dari JSON
    Serial.println("Servo 360 : " + String(x));

    //servonya
    if (x == 0){
      servo0.write(90);
    }
    else if (x == -1){
      servo0.write(80);
    }
    else if (x == 1){
      servo0.write(100);
    }

    // Kirim respons sukses ke klien
    Server.sendHeader("Access-Control-Allow-Origin", "*");
    Server.send(200, "application/json", "{\"status\":\"OK\"}");
}

void setServo2(){
  String json = Server.arg("plain");

  StaticJsonDocument<200> doc;
  DeserializationError error = deserializeJson(doc, json);

  int x = doc["value"];
  Serial.print("Servo 2 : ");
  Serial.println(x);

  servo2.write(x);

  Server.sendHeader("Access-Control-Allow-Origin", "*");
  Server.send(200, "application/json", "{\"status\":\"OK\"}");
}
/**
void servotarik(){
  Serial.println("servo narik jalan bos");
  Serial.println(degree);
}

**/
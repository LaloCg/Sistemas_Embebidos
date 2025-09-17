#define BLYNK_PRINT Serial

#define BLYNK_TEMPLATE_ID "TMPL2LzPQL1iJ"
#define BLYNK_TEMPLATE_NAME "servoHilos"
#define BLYNK_AUTH_TOKEN "6uUovuHqFEVuDDEK1pScOmhZomXXw3E9"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <SPI.h>
#include <ESP32Servo.h>

Servo myServo;
int target = 0; // angulos de giro
TaskHandle_t Tarea0; // se invoca la subrutina 0
int k;
int h;
int estado1;
int leds[10] = {15, 2, 4, 16, 17, 14, 27, 26, 25, 33};

char ssid[] = "POCO X5 Pro 5G";
char pass[] = "tew9xznh43guizy";
BlynkTimer timer;

void sendSensor() {
  int h = analogRead(34);
  target = map(h, 0, 4095, 0, 180);
  myServo.write(target);
  Blynk.virtualWrite(V1, target);
}

BLYNK_WRITE(V2) {
  estado1 = param.asInt();

  if (estado1 == 1) {
    for (k = 0; k < 11; k++) {
      digitalWrite(leds[k], HIGH);
      delay(500);
      digitalWrite(leds[k], LOW);
    }
  } 
  else {
    for (int k = 9; k >= 0; k--) {
      digitalWrite(leds[k], HIGH);
      delay(500);
      digitalWrite(leds[k], LOW);
    }
  }
}

void setup() {
  Serial.begin(9600);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  timer.setInterval(1000L, sendSensor);

  myServo.attach(5);

  for (int k = 0; k < 11; k++) {
    pinMode(leds[k], OUTPUT);
  }

  xTaskCreatePinnedToCore(loop0, "Tarea_0", 10000, NULL, 1, &Tarea0, 0);
}

void loop() {
  Blynk.run();
}

void loop0(void *parameter) {
  while (true) {
    timer.run();
    myServo.write(target);
    delay(50);
  }
}
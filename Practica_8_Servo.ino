/* Comment this out to disable prints and save space */
#define BLYNK_PRINT Serial

#define BLYNK_TEMPLATE_ID "TMPL2swYWav0C"
#define BLYNK_TEMPLATE_NAME "ControlServo"
#define BLYNK_AUTH_TOKEN "Xd0VU8IvDK98H4-SApoaBOgcMmHNXJHU"


#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <SPI.h>
#include <ESP32Servo.h>

// Your WiFi credentials.
// Set password to "" for open networks.
char ssid[] = "POCO X5 Pro 5G";
char pass[] = "tew9xznh43guizy";

BlynkTimer timer;
Servo myServo;
int angulo;
int estado;
int h;
BLYNK_WRITE(V2){
  estado=param.asInt();
}
void Manual(){
  if(estado==1){
    h = analogRead(34);
    angulo = map(h,0,4095,0,180);
    myServo.write(angulo);
    Blynk.virtualWrite(V1,angulo);

  }
}

void setup()
{
  // Debug console
  Serial.begin(115200);
  myServo.attach(19);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  timer.setInterval(1000, Manual);
}

void loop()
{
  Blynk.run();
  timer.run();
}

BLYNK_WRITE(V0){
  if(estado==0){
    angulo=param.asInt();
    myServo.write(angulo);
    Blynk.virtualWrite(V1,angulo);

  }
}



/* Comment this out to disable prints and save space */
#define BLYNK_PRINT Serial

/* Fill in information from Blynk Device Info here */
//#define BLYNK_TEMPLATE_ID           "TMPxxxxxx"
//#define BLYNK_TEMPLATE_NAME         "Device"
//#define BLYNK_AUTH_TOKEN            "YourAuthToken"

#define BLYNK_TEMPLATE_ID "TMPL2cqUHmNbi"
#define BLYNK_TEMPLATE_NAME "practica2"
#define BLYNK_AUTH_TOKEN "upe6z4t9J1bnQ3uycK1ZZHs9XoG3r_it"


#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

// Your WiFi credentials.
// Set password to "" for open networks.
char ssid[] = "POCO X5 Pro 5G";
char pass[] = "tew9xznh43guizy";

int estado1; // variable conmutacio derecha
int estado2; // variable conmutacio izquierda
int k; // una varible para control de vector
int leds[7] = {15, 2, 4, 16, 17, 5, 18}; // estos son los pines fisicos de accondicionamiento del ESP32


void setup()
{
  // Debug console
  Serial.begin(115200);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  // inicializar los pines de salida

  for(k=0; k<8;k++){
    pinMode(leds[k],OUTPUT);
  }

}

void loop()
{

  Blynk.run();
}

BLYNK_WRITE(V0){
  estado1 = param.asInt();
  if(estado1 == 1){
    for(k=0;k<8;k++){
      digitalWrite(leds[k],HIGH);
      delay(200);
      digitalWrite(leds[k],LOW);
    }
  }
  else{
    delay(500);
    Serial.println("....stop carrier....");
  }
}


BLYNK_WRITE(V1){
  estado2 = param.asInt();
  if(estado2 == 1){
    for(k=8;k>=0;k--){
      digitalWrite(leds[k],HIGH);
      delay(200);
      digitalWrite(leds[k],LOW);
    }
  }
  else{
    delay(500);
    Serial.println("....stop carrier....");
  }
}


/* Comment this out to disable prints and save space */
#define BLYNK_PRINT Serial

/* Fill in information from Blynk Device Info here */
//#define BLYNK_TEMPLATE_ID           "TMPxxxxxx"
//#define BLYNK_TEMPLATE_NAME         "Device"
//#define BLYNK_AUTH_TOKEN            "YourAuthToken"

#define BLYNK_TEMPLATE_ID "TMPL2XNZV3lEz"
#define BLYNK_TEMPLATE_NAME "PracticaLedsOnOff"
#define BLYNK_AUTH_TOKEN "8jSCNdh1Vgc01sHhwq2m9hNuR-irdYg5"


#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

#define rojo 15
#define azul 16
#define verde 17

// Your WiFi credentials.
// Set password to "" for open networks.
char ssid[] = "POCO X5 Pro 5G";
char pass[] = "tew9xznh43guizy";

int estado1;
int estado2;
int estado3;

void setup()
{
  // Debug console
  Serial.begin(9600);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  pinMode(rojo, OUTPUT);
  pinMode(azul, OUTPUT);
  pinMode(verde, OUTPUT);
}

void loop()
{
  Blynk.run();
}

BLYNK_WRITE(V0){
  estado1=param.asInt();
  digitalWrite(rojo,estado1);
}

BLYNK_WRITE(V1){
  estado2=param.asInt();
  digitalWrite(azul,estado2);
}

BLYNK_WRITE(V2){
  estado3=param.asInt();
  digitalWrite(verde,estado3);
}


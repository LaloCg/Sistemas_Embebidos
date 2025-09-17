
#define BLYNK_PRINT Serial

/* Fill in information from Blynk Device Info here */
#define BLYNK_TEMPLATE_ID "TMPL26Ww1Fyr4"
#define BLYNK_TEMPLATE_NAME "Practica5"
#define BLYNK_AUTH_TOKEN "f-mcZmxg5DW4CsjNGyQKQ31OxXP096tC"


#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

// Your WiFi credentials.
// Set password to "" for open networks.
char ssid[] = "POCO X5 Pro 5G";
char pass[] = "tew9xznh43guizy";

int estado1;
int estado2;
int estado3;

#define D0 15
#define D1 2
#define D2 4

void setup()
{
  // Debug console
  Serial.begin(9600);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop()
{
  Blynk.run();
}

BLYNK_WRITE (V0){
  estado1=param.asInt();
  analogWrite(D0,estado1);
  Blynk.virtualWrite(V1,estado1);  
}

BLYNK_WRITE (V1){
  estado2=param.asInt();
  analogWrite(D1,estado2);
  Blynk.virtualWrite(V1,estado2);
  
}
BLYNK_WRITE (V2){
  estado3=param.asInt();
  analogWrite(D2,estado3);
  Blynk.virtualWrite(V2,estado3);
  
}
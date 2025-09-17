
/* Comment this out to disable prints and save space */
#define BLYNK_PRINT Serial

/* Fill in information from Blynk Device Info here */
//#define BLYNK_TEMPLATE_ID           "TMPxxxxxx"
//#define BLYNK_TEMPLATE_NAME         "Device"
//#define BLYNK_AUTH_TOKEN            "YourAuthToken"

#define BLYNK_TEMPLATE_ID "TMPL2kclJk8LB"
#define BLYNK_TEMPLATE_NAME "Practica7"
#define BLYNK_AUTH_TOKEN "sGtagqc3fJjDZjBQ-jTyUECEAL_Xk7ys"


/*
#define BLYNK_TEMPLATE_ID "TMPL2swYWav0C"
#define BLYNK_TEMPLATE_NAME "ControlServo"
#define BLYNK_AUTH_TOKEN "Xd0VU8IvDK98H4-SApoaBOgcMmHNXJHU"
*/

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

// Your WiFi credentials.
// Set password to "" for open networks.
char ssid[] = "POCO X5 Pro 5G";
char pass[] = "tew9xznh43guizy";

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




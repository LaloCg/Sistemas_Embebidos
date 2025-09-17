#include<WiFi.h>

char* ssid="POCO X5 Pro 5G";
char* password = "tew9xznh43guizy";



void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  Serial.println("\n WIFI STATION");
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid,password);
  Serial.print("Conectado");
  while(WiFi.status()!=WL_CONNECTED){
    delay(500);
    Serial.print(".");
  }
  Serial.println("WiFi Ready");
  Serial.print("Mi direccion IP!");
  Serial.print(WiFi.localIP());
}

void loop() {
  // put your main code here, to run repeatedly:

  int power = WiFi.RSSI();
  Serial.printf("Signal DB %d\n", power);
  delay(5000);
}

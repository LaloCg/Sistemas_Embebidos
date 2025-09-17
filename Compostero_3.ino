#define BLYNK_PRINT Serial

#define BLYNK_TEMPLATE_ID "TMPL265uWBE0q"
#define BLYNK_TEMPLATE_NAME "Compostero 1"
#define BLYNK_AUTH_TOKEN "Kj9_C5mZkR2wIoS7B21oCMTGC1YAprX1"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <SPI.h>
#include <ESP32Servo.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <LiquidCrystal.h>

// LCD
LiquidCrystal lcd(14, 27, 26, 25, 33, 32); // RS, EN, D4, D5, D6, D7

// Sensor de temperatura
#define ONE_WIRE_BUS 15
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

// Sensor de humedad
const int humedadPin = 34;

// Relevadores
#define RELE_FOCO 21
#define RELE_VENTILADOR 19
#define RELE_BOMBA 22

// Variables compartidas
float temperatura = 0.0;
float humedad = 0.0;
bool focoOn = false;
bool ventiladorOn = false;
bool bombaOn = false;

SemaphoreHandle_t xMutex;

char ssid[] = "POCO X5 Pro 5G";
char pass[] = "tew9xznh43guizy";
BlynkTimer timer;

int estadoA;
int estadoF;
int estadoV;
int estadoB;

// Cambio de manual a automatico
BLYNK_WRITE(V0) {
  estadoA = param.asInt();
};

// Encender/ Apagar Foco
BLYNK_WRITE(V6) {
  estadoF = param.asInt();
  if (estadoA == 0){
    digitalWrite(RELE_FOCO, estadoF);
  };
};

// Encender/ Apagar Ventilador
BLYNK_WRITE(V7) {
  estadoV = param.asInt();
  if (estadoA == 0){
    digitalWrite(RELE_VENTILADOR, estadoV);
  };
};

// Encender/ Apagar Bomba
BLYNK_WRITE(V8) {
  estadoB = param.asInt();
  if (estadoA == 0){
    digitalWrite(RELE_BOMBA, estadoB);
  };
};

void setup() {
  Serial.begin(115200);
  delay(1000);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  

  Serial.println("=== Iniciando sistema ===");

  // LCD
  lcd.begin(20, 4);
  lcd.print("Iniciando LCD...");
  delay(1000);
  lcd.clear();

  // Sensores
  sensors.begin();
  Serial.println("Sensor de temperatura OK");

  // Relevadores
  pinMode(RELE_FOCO, OUTPUT);
  pinMode(RELE_VENTILADOR, OUTPUT);
  pinMode(RELE_BOMBA, OUTPUT);

  digitalWrite(RELE_FOCO, LOW);
  digitalWrite(RELE_VENTILADOR, LOW);
  digitalWrite(RELE_BOMBA, LOW);

  // Mutex
  xMutex = xSemaphoreCreateMutex();

  // Crear tareas
  xTaskCreatePinnedToCore(sensorTask, "SensorTask", 2048, NULL, 1, NULL, 0);
  xTaskCreatePinnedToCore(controlTask, "ControlTask", 2048, NULL, 1, NULL, 1);
  xTaskCreatePinnedToCore(lcdTask, "LCDTask", 2048, NULL, 1, NULL, 1);

  //timer.setInterval(1000, sensorTask);
}

void loop() {
   Blynk.run();
}

// === Tarea: Sensor ===
void sensorTask(void *pvParameters) {
  while (true) {
    sensors.requestTemperatures();
    float t = sensors.getTempCByIndex(0);
    int humedadRaw = analogRead(humedadPin);
    float h = map(humedadRaw, 0, 4095, 100, 0); // Mapeo inverso

    xSemaphoreTake(xMutex, portMAX_DELAY);
    temperatura = t;
    humedad = h;
    xSemaphoreGive(xMutex);

    Serial.print("[Sensor] Temp: ");
    Serial.print(t);
    Serial.print(" C | Humedad: ");
    Serial.print(h);
    Serial.println(" %");

     Blynk.virtualWrite(V1, t);
     Blynk.virtualWrite(V2, h);

    vTaskDelay(pdMS_TO_TICKS(2000));
  }
}

// === Tarea: Control automático ===
void controlTask(void *pvParameters) {
  while (true) {
    xSemaphoreTake(xMutex, portMAX_DELAY);
    float t = temperatura;
    float h = humedad;
    xSemaphoreGive(xMutex);

    // Lógica de control automática
    if (t < 25.0) {
      focoOn = true;
      ventiladorOn = false;
    } else if (t > 35.0) {
      focoOn = false;
      ventiladorOn = true;
    } else {
      focoOn = false;
      ventiladorOn = false;
    }

    bombaOn = (h < 50.0);

    digitalWrite(RELE_FOCO, focoOn ? LOW : HIGH);
    digitalWrite(RELE_VENTILADOR, ventiladorOn ? LOW : HIGH);
    digitalWrite(RELE_BOMBA, bombaOn ? HIGH : LOW);

    Serial.println(bombaOn);
    Serial.print("[Control] Foco: ");
    Serial.print(focoOn ? "ON" : "OFF");
    Serial.print(" | Ventilador: ");
    Serial.print(ventiladorOn ? "ON" : "OFF");
    Serial.print(" | Bomba: ");
    Serial.println(bombaOn ? "ON" : "OFF");

    vTaskDelay(pdMS_TO_TICKS(2000));
  }
}

// === Tarea: LCD ===
void lcdTask(void *pvParameters) {
  while (true) {
    xSemaphoreTake(xMutex, portMAX_DELAY);
    float t = temperatura;
    float h = humedad;
    bool foco = focoOn;
    bool vent = ventiladorOn;
    bool bomba = bombaOn;
    xSemaphoreGive(xMutex);

    lcd.setCursor(0, 0);
    lcd.print("Temp: ");
    lcd.print(t, 1);
    lcd.print(" C   ");

    lcd.setCursor(0, 1);
    lcd.print("Humedad: ");
    lcd.print(h, 0);
    lcd.print("%    ");

    lcd.setCursor(0, 2);
    lcd.print("F:");
    lcd.print(foco ? "ON " : "OFF");
    lcd.print(" V:");
    lcd.print(vent ? "ON " : "OFF");

    lcd.setCursor(0, 3);
    lcd.print("B:");
    lcd.print(bomba ? "ON " : "OFF");

    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

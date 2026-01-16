// ======================================================
// 🔥 FIRE + 🧪 GAS + 🌡 DHT11 + 🔔 BUZZER + Blynk + Python Serial
// Sends "FIRE" when flame is detected, "SAFE" otherwise
// Prints "SMOKE ALERT" when gas > 2150
// ======================================================

#define BLYNK_TEMPLATE_ID "****PASTE UR TEMPLATE ID HERE****"
#define BLYNK_TEMPLATE_NAME "Fire Alarm System"
#define BLYNK_AUTH_TOKEN "****PASTE UR AUTH TOKEN HERE****"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include "DHT.h"

// ---------- Pin Definitions ----------
const int flameSensorPin = 18; // Flame sensor D0 (LOW = fire)
const int gasSensorPin = 34;   // MQ2 analog output
const int buzzerPin = 25;      // Buzzer
const int dhtPin = 4;          // DHT11 data pin

// ---------- DHT Configuration ----------
#define DHTTYPE DHT11
DHT dht(dhtPin, DHTTYPE);

// ---------- Wi-Fi ----------
char ssid[] = "** UR WIFI NAME**";
char pass[] = "**UR WIFI PASS**";

// ---------- Calibration ----------
int gasBaseline = 0;
int calibrationSamples = 20;
int GAS_THRESHOLD = 1500;  // you asked for this specific limit

void calibrateMQ2()
{
  Serial.println("🧪 Calibrating MQ2... Please wait 10s in clean air");
  long total = 0;
  for (int i = 0; i < calibrationSamples; i++)
  {
    total += analogRead(gasSensorPin);
    delay(500);
  }
  gasBaseline = total / calibrationSamples;
  Serial.print("✅ MQ2 Baseline: ");
  Serial.println(gasBaseline);
}

void setup()
{
  Serial.begin(115200);
  delay(500);

  pinMode(flameSensorPin, INPUT_PULLUP);
  pinMode(gasSensorPin, INPUT);
  pinMode(buzzerPin, OUTPUT);

  dht.begin();
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  calibrateMQ2();

  Serial.println("🔥🧪🌡 System Ready");
  Serial.println("-------------------------------------------------");
}

void loop()
{
  Blynk.run();

  // ---------- Read Sensors ----------
  int flameDetected = digitalRead(flameSensorPin);
  int gasValue = analogRead(gasSensorPin);
  bool flameAlert = (flameDetected == LOW);
  bool gasAlert = (gasValue > GAS_THRESHOLD);

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  // ---------- Gas Alert ----------
  if (gasAlert)
  {
    Serial.println("SMOKE ALERT");
  }

  // ---------- Send to Serial for Python ----------
  if (flameAlert)
  {
    Serial.println("FIRE");
    digitalWrite(buzzerPin, HIGH); // Buzzer ON only for flame
  }
  else
  {
    Serial.println("SAFE");
    digitalWrite(buzzerPin, LOW);
  }

  // ---------- Send Data to Blynk ----------
  Blynk.virtualWrite(V0, gasValue);
  Blynk.virtualWrite(V1, temperature);
  Blynk.virtualWrite(V2, humidity);
  Blynk.virtualWrite(V3, flameAlert ? 1 : 0);
  Blynk.virtualWrite(V4, gasAlert ? 1 : 0);

  // ---------- Debug Output ----------
  Serial.print("Gas: ");
  Serial.print(gasValue);
  Serial.print(" | Temp: ");
  Serial.print(temperature);
  Serial.print("°C | Humidity: ");
  Serial.print(humidity);
  Serial.print("% | Flame: ");
  Serial.println(flameAlert ? "🔥 FIRE" : "✅ SAFE");

  delay(2000);
}

#include <Arduino.h>
#include <DHT.h>
#include "Helper.h"
#include <WiFi.h>
#include "Mode_control.h"
#include "GPIO.h"

DHT dht22(DHT22_PIN, DHT22);

unsigned long lastReportMillis = 0;
const unsigned long reportInterval = 1000;

void setup() {
  Serial.begin(9600);
  setupWiFi();
  setupMQTT();

  if (isMQTTConnected())
  {
    Serial.println("MQTT da ket noi");
  }
  else
  {
    Serial.println("MQTT chua ket noi");
  }

  pinMode(FAN_RELAY_PIN, OUTPUT);
  pinMode(MAY_BOM_PIN, OUTPUT);
  pinMode(DO_AM_DAT_PIN, INPUT);
  pinMode(ANH_SANG_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  dht22.begin();
}

void loop() {
  unsigned long currentMillis = millis();
  if (currentMillis - lastReportMillis < reportInterval) {
    return;
  }
  lastReportMillis = currentMillis;

  // DHT22
  float humidity = dht22.readHumidity();
  float temperature = dht22.readTemperature();

  if (isnan(humidity) || isnan(temperature))
  {
    Serial.println("Loi khi doc du lieu tu DHT22!");
  }

  Serial.print("Nhiet do: ");
  Serial.print(temperature);
  Serial.print(" Do C \n");
  Serial.print("Do am: ");
  Serial.print(humidity);
  Serial.println(" %");

  // Do am dat
  int doAmDat = analogRead(DO_AM_DAT_PIN);
  Serial.print("Do am dat: ");
  Serial.println(doAmDat);

  //reconnectWiFi();

  // LDR digital
  int lightState = docAnhSangDigital();
  const char* lightLabel = (lightState == LOW) ? "Light" : "Dark";
  Serial.print("LDR: ");
  Serial.println(lightLabel);

  // MQTT
  mqttLoop();
  if (!isnan(humidity) && !isnan(temperature))
  {
    publishSensorData(doAmDat, humidity, temperature, lightState);
  }

  // Dieu khien quat va bom
  DieuKhienThietBi(doAmDat, humidity, temperature, lightState);

}
#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include "Helper.h"
#include "GPIO.h"
#include "Mode_control.h"

const char* ssid = "Radagon";
const char* password = "vjuvietnhat";
const char* mqttServer = "broker.hivemq.com";
const int mqttPort = 1883;
const char* mqttClientId = "ESP32_GreenHouse";
const char* mqttTopic = "GreenHouse/sensors";
const char* mqttControlTopic = "GreenHouse/commands";

WiFiClient espClient;
PubSubClient mqttClient(espClient);

void setupWiFi()
{
    Serial.print("Dang ket noi WiFi...");
    WiFi.begin(ssid, password);
    unsigned long startMillis = millis();

    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
        if (millis() - startMillis > 15000)
        {
            break;
        }
    }

    if (WiFi.status() == WL_CONNECTED)
    {
        Serial.println("\nWiFi da ket noi!");
        Serial.print("IP: ");
        Serial.println(WiFi.localIP());
    }
    else
    {
        Serial.println("\nLoi ket noi WiFi!");
    }
}

void processMqttCommand(const String &msg)
{
    if (msg == "pump_auto_on")
    {
        setPumpAutoMode(true);
        return;
    }
    if (msg == "pump_auto_off")
    {
        setPumpAutoMode(false);
        return;
    }
    if (msg == "fan_auto_on")
    {
        setFanAutoMode(true);
        return;
    }
    if (msg == "fan_auto_off")
    {
        setFanAutoMode(false);
        return;
    }
    if (msg == "led_auto_on")
    {
        setLedAutoMode(true);
        return;
    }
    if (msg == "led_auto_off")
    {
        setLedAutoMode(false);
        return;
    }
    if (msg == "pump_manual_on")
    {
        setPumpAutoMode(false);
        setPumpManualState(true);
        return;
    }
    if (msg == "pump_manual_off")
    {
        setPumpAutoMode(false);
        setPumpManualState(false);
        return;
    }
    if (msg == "fan_manual_on")
    {
        setFanAutoMode(false);
        setFanManualState(true);
        return;
    }
    if (msg == "fan_manual_off")
    {
        setFanAutoMode(false);
        setFanManualState(false);
        return;
    }
    if (msg == "led_manual_on")
    {
        setLedAutoMode(false);
        setLedManualState(true);
        return;
    }
    if (msg == "led_manual_off")
    {
        setLedAutoMode(false);
        setLedManualState(false);
        return;
    }

    Serial.print("Lenh MQTT khong hop le: ");
    Serial.println(msg);
}

void mqttCallback(char* topic, byte* payload, unsigned int length)
{
    String msg;
    for (unsigned int i = 0; i < length; i++)
    {
        msg += (char)payload[i];
    }
    Serial.print("Nhan lenh MQTT: ");
    Serial.println(msg);
    processMqttCommand(msg);
}

static bool connectMQTT()
{
    if (WiFi.status() != WL_CONNECTED)
    {
        setupWiFi();
    }

    if (!WiFi.isConnected())
    {
        return false;
    }

    if (mqttClient.connected())
    {
        return true;
    }

    mqttClient.setServer(mqttServer, mqttPort);
    mqttClient.setCallback(mqttCallback);
    Serial.print("Dang ket noi MQTT...");

    if (mqttClient.connect(mqttClientId))
    {
        mqttClient.subscribe(mqttControlTopic);
        Serial.println("OK");
        return true;
    }

    Serial.print("LOI, state=");
    Serial.println(mqttClient.state());
    return false;
}

void setupMQTT()
{
    mqttClient.setServer(mqttServer, mqttPort);
    connectMQTT();
}

void mqttLoop()
{
    if (!mqttClient.connected())
    {
        connectMQTT();
    }

    mqttClient.loop();
}

bool isMQTTConnected()
{
    return mqttClient.connected();
}

void publishSensorData(int doAmDat, float humidity, float temperature, int lightState)
{
    if (!mqttClient.connected())
    {
        return;
    }

    const char* lightLabel = (lightState == HIGH) ? "Light" : "Dark";
    char payload[256];
    snprintf(payload, sizeof(payload),
             "{\"temperature\":%.1f,\"humidity\":%.1f,\"soil\":%d,\"light_state\":%d,\"light_status\":\"%s\",\"pump_auto\":%s,\"fan_auto\":%s,\"led_auto\":%s,\"pump_on\":%s,\"fan_on\":%s,\"led_on\":%s}",
             temperature,
             humidity,
             doAmDat,
             lightState,
             lightLabel,
             isPumpAutoMode() ? "true" : "false",
             isFanAutoMode() ? "true" : "false",
             isLedAutoMode() ? "true" : "false",
             getPumpState() ? "true" : "false",
             getFanState() ? "true" : "false",
             getLedState() ? "true" : "false");

    if (!mqttClient.publish(mqttTopic, payload))
    {
        Serial.println("Loi publish MQTT");
    }
}

int docAnhSangDigital()
{
    return digitalRead(ANH_SANG_PIN);
}

void reconnectWiFi()
{
    if (WiFi.status() != WL_CONNECTED)
    {
        Serial.print("Mat ket noi! Dang ket noi lai WiFi...");
        WiFi.reconnect();
        delay(5000);
    }
}
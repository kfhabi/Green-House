#ifndef HELPER_H
#define HELPER_H

// WiFi and MQTT helper functions
void setupWiFi();
void reconnectWiFi();
void setupMQTT();
void mqttLoop();
bool isMQTTConnected();
void publishSensorData(int doAmDat, float humidity, float temperature, int lightState);

// Doc trang thai anh sang tu cam bien LDR (digital)
int docAnhSangDigital();

#endif
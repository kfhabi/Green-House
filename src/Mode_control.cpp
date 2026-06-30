#include "Mode_control.h"
#include <Arduino.h>
#include "GPIO.h"

bool pumpAutoMode = true;
bool fanAutoMode = true;
bool ledAutoMode = true;

bool pumpManualState = false;
bool fanManualState = false;
bool ledManualState = false;

bool pumpState = false;
bool fanState = false;
bool ledState = false;

// Máy bơm
const int AM_THAP = 1200;    // thay đổi thành HIGH nếu cảm biến digital báo khô bằng HIGH
const int AM_CAO = 1800;

// Quạt
const float NGUONG_NHIET_CAO = 32.0;
const float NGUONG_NHIET_THAP = 26.0;
const int NGUONG_AM_CAO = 60;
const int NGUONG_AM_THAP = 40;

// LED
const int SANG = 0;
const int TOI = 1;

void ChuyenDoiCheDo()
{
    pumpAutoMode = !pumpAutoMode;
    fanAutoMode = !fanAutoMode;
    ledAutoMode = !ledAutoMode;

    if (pumpAutoMode && fanAutoMode && ledAutoMode)
    {
        Serial.println("Chuyen sang che do tu dong cho tat ca thiet bi");
    }
    else
    {
        Serial.println("Chuyen sang che do thu cong cho tat ca thiet bi");
        digitalWrite(FAN_RELAY_PIN, LOW);
        digitalWrite(MAY_BOM_PIN, LOW);
        digitalWrite(LED_PIN, LOW);
        pumpState = fanState = ledState = false;
    }
}

bool CheDoTuDong()
{
    return pumpAutoMode && fanAutoMode && ledAutoMode;
}

static void updateDigitalOutput(int pin, bool desiredState, bool &currentState)
{
    if (desiredState != currentState)
    {
        digitalWrite(pin, desiredState ? HIGH : LOW);
        currentState = desiredState;
    }
}

void DieuKhienThietBi(int doAmDat, float doAm, float nhietDo, int anhSang)
{
    // Bom
    if (pumpAutoMode)
    {
        bool shouldOn = doAmDat < AM_THAP;
        updateDigitalOutput(MAY_BOM_PIN, shouldOn, pumpState);
    }
    else
    {
        updateDigitalOutput(MAY_BOM_PIN, pumpManualState, pumpState);
    }

    // Quat
    if (fanAutoMode)
    {
        bool shouldOn = doAm > NGUONG_AM_CAO || nhietDo > NGUONG_NHIET_CAO;
        updateDigitalOutput(FAN_RELAY_PIN, shouldOn, fanState);
    }
    else
    {
        updateDigitalOutput(FAN_RELAY_PIN, fanManualState, fanState);
    }

    // LED
    if (ledAutoMode)
    {
        bool shouldOn = (anhSang == TOI);
        updateDigitalOutput(LED_PIN, shouldOn, ledState);
    }
    else
    {
        updateDigitalOutput(LED_PIN, ledManualState, ledState);
    }
}

void setPumpAutoMode(bool enabled)
{
    pumpAutoMode = enabled;
    Serial.print("Pump auto mode: ");
    Serial.println(enabled ? "ON" : "OFF");
}

void setFanAutoMode(bool enabled)
{
    fanAutoMode = enabled;
    Serial.print("Fan auto mode: ");
    Serial.println(enabled ? "ON" : "OFF");
}

void setLedAutoMode(bool enabled)
{
    ledAutoMode = enabled;
    Serial.print("LED auto mode: ");
    Serial.println(enabled ? "ON" : "OFF");
}

void setPumpManualState(bool on)
{
    pumpManualState = on;
    Serial.print("Pump manual state: ");
    Serial.println(on ? "ON" : "OFF");
}

void setFanManualState(bool on)
{
    fanManualState = on;
    Serial.print("Fan manual state: ");
    Serial.println(on ? "ON" : "OFF");
}

void setLedManualState(bool on)
{
    ledManualState = on;
    Serial.print("LED manual state: ");
    Serial.println(on ? "ON" : "OFF");
}

bool isPumpAutoMode()
{
    return pumpAutoMode;
}

bool isFanAutoMode()
{
    return fanAutoMode;
}

bool isLedAutoMode()
{
    return ledAutoMode;
}

bool getPumpState()
{
    return pumpState;
}

bool getFanState()
{
    return fanState;
}

bool getLedState()
{
    return ledState;
}

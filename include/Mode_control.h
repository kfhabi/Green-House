#ifndef MODE_CONTROL_H
#define MODE_CONTROL_H
#include <DHT.h>

extern DHT dht22;

// Function prototypes for mode control
void ChuyenDoiCheDo();
bool CheDoTuDong();
void DieuKhienThietBi(int doAmDat, float doAm, float nhietDo, int anhSang);

// Per-device auto/manual control
void setPumpAutoMode(bool enabled);
void setFanAutoMode(bool enabled);
void setLedAutoMode(bool enabled);
void setPumpManualState(bool on);
void setFanManualState(bool on);
void setLedManualState(bool on);

bool isPumpAutoMode();
bool isFanAutoMode();
bool isLedAutoMode();
bool getPumpState();
bool getFanState();
bool getLedState();

#endif // MODE_CONTROL_H
#include <Arduino.h>
#include <Preferences.h>
#include <BLEUtils.h>

class PrefCallback : public BLECharacteristicCallbacks {
    private:
        const char* prefName;
        const bool isInt;
        const bool isFailMode;
        Preferences* prefs;

    public:
        PrefCallback(Preferences* preferences, const char* preferenceName, bool isInt = false, bool isFailMode = false)
            : prefName(preferenceName), isInt(isInt), isFailMode(isFailMode), prefs(preferences) {}
        void onWrite(BLECharacteristic *pLedCharacteristic);
};
#include <PrefCallback.hpp>

void PrefCallback::onWrite(BLECharacteristic *pLedCharacteristic)
{
    std::string value = pLedCharacteristic->getValue();
    if (!value.empty())
    {
        if (isFailMode && value != "0" && value != "1")
        {
            Serial.printf("Invalid fail mode for %s; expected 0 (FAIL_SECURE) or 1 (FAIL_SAFE)\n", prefName);
            return;
        }

        Serial.printf("CALLBACK FOR %s\n", prefName);
        Serial.printf("READ VAL: %s\n", value.c_str());

        if (isInt)
        {
            prefs->putInt(prefName, atoi(value.c_str()));
        }
        else
        {
            prefs->putString(prefName, value.c_str());
        }
    }
}
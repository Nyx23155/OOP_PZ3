#pragma once
#include "GSMDevice.h"
using namespace std;

class EmbeddedGSMDevice : public GSMDevice
{
private:
    double frequencyMHz;

public:
    EmbeddedGSMDevice(int id, Date* date, const string& phoneNumber, char radioRange, double freqMHz)
        : GSMDevice(id, date, phoneNumber, radioRange),
        frequencyMHz(freqMHz) {}

    double getFrequencyMHz() const { return frequencyMHz; }

    string getInfo() const override {
        return "ID: " + to_string(id) +
               ", Inventory Date: " + inventoryDate->toString() +
               ", Phone: " + phoneNumber +
               ", RadioRange: " + string(1, radioRange) +
               ", ControlFreqMHz: " + to_string(frequencyMHz);
    }
};
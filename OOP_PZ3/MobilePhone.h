#pragma once
#include "GSMDevice.h"
using namespace std;

class MobilePhone : public GSMDevice
{
private:
    string model;
    string manufacturer;

public:
    MobilePhone(int id, Date* date, const string& phoneNumber, char radioRange,
                const string& manufacturer, const string& model)
        : GSMDevice(id, date, phoneNumber, radioRange),
          model(model), manufacturer(manufacturer) {}

    string getInfo() const override {
        return "ID: " + to_string(id) +
               ", Inventory Date: " + inventoryDate->toString() +
               ", Phone: " + phoneNumber +
               ", RadioRange: " + string(1, radioRange) +
               ", Manufacturer: " + manufacturer +
               ", Model: " + model;
    }
};
#pragma once
#include <string>
#include "InventoryDevice.h"
using namespace std;

class GSMDevice : public InventoryDevice
{
protected:
    string phoneNumber;
    char radioRange; // 450MHz, 900MHz, 1800MHz, 1900MHz

    GSMDevice(int id, Date* date, const string& phoneNumber, char radioRange)
        : InventoryDevice(id, date), phoneNumber(phoneNumber), radioRange(radioRange) {}

public:
    virtual string getInfo() const override = 0;
};


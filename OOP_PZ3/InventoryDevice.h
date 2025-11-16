#pragma once
#include <string>
#include "Date.h"
using namespace std;

class InventoryDevice
{
public:
    InventoryDevice(int id, Date* date) : id(id), inventoryDate(date) {}
    virtual ~InventoryDevice() { delete inventoryDate; }

    virtual string getInfo() const = 0;

protected:
    int id;
    Date* inventoryDate;
};
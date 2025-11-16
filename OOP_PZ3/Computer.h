#pragma once
#include "InventoryDevice.h"
#include <string>
using namespace std;

class Computer : public InventoryDevice
{
	public:
	Computer(int id, Date* date, const string& cpu, int ram, int hdd)
		: InventoryDevice(id, date), cpu(cpu), ram(ram), hdd(hdd) {}
	string getInfo() const {
		return "ID: " + to_string(id) +
			   ", Inventory Date: " + inventoryDate->toString() +
			   ", CPU: " + cpu +
			   ", RAM: " + to_string(ram) + "GB" +
			   ", HDD: " + to_string(hdd) + "GB";
	}

private:
	string cpu;
	int ram;
	int hdd;
};


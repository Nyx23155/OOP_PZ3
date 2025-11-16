#pragma once
#include "Computer.h"
#include <vector>
#include <string>
using namespace std;

class ServerComputer : public Computer
{
private:
    int countHDD;
    int countConnectionInterfaces;
    vector<string> macAddresses;

public:
    ServerComputer(int id, Date* date, const string& cpu, int ram, int hdd,
        int countHDD = 0, int countConnectionInterfaces = 0)
        : Computer(id, date, cpu, ram, hdd),
        countHDD(countHDD),
        countConnectionInterfaces(countConnectionInterfaces) {
    }

    int getCountHDD() const { return countHDD; }
    int getCountConnectionInterfaces() const { return countConnectionInterfaces; }

    const vector<string>& getMacAddresses() const { return macAddresses; }
    void addMacAddress(const string& mac) { macAddresses.push_back(mac); }
};
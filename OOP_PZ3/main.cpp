#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <cctype>

#define _CRT_SECURE_NO_WARNINGS
using namespace std;

struct Device {
    string type;
    map<string, string> attrs; // унікальні атрібути
    int year = 0, month = 0, day = 0;
};

static inline string trim(const string& s) {
    size_t b = 0, e = s.size();
    while (b < e && isspace((unsigned char)s[b])) ++b;
    while (e > b && isspace((unsigned char)s[e - 1])) --e;
    return s.substr(b, e - b);
}

void parseDate(const string& dateStr, int& y, int& m, int& d) {
    // Очікується формат YYYY/MM/DD (у разі помилки розбору — нулі)
    y = m = d = 0;
    if (dateStr.empty()) return;
    sscanf_s(dateStr.c_str(), "%d/%d/%d", &y, &m, &d);
}

vector<Device> readInventoryFile(const string& filename) {
    ifstream in(filename);
    vector<Device> devices;
    if (!in.is_open()) {
        cerr << "Cannot open inventory file: " << filename << endl;
        return devices;
    }

    string line;
    Device current;
    bool hasCurrent = false;

    while (getline(in, line)) {
        string tline = trim(line);
        if (tline.empty()) {
            if (hasCurrent) {
                devices.push_back(current);
                current = Device();
                hasCurrent = false;
            }
            continue;
        }

        // Заголовок
        if (!tline.empty() && tline.back() == ':') {
            if (hasCurrent) { // попередній блок не був відокремлений порожнім рядком
                devices.push_back(current);
                current = Device();
            }
            current.type = tline.substr(0, tline.size() - 1);
            hasCurrent = true;
            continue;
        }

        // Розбір key="value"
        size_t eq = tline.find('=');
        if (eq != string::npos) {
            string key = trim(tline.substr(0, eq));
            string val;
            // Витягти значення між першою і останньою лапкою (якщо є)
            size_t firstQuote = tline.find('"', eq);
            size_t lastQuote = string::npos;
            if (firstQuote != string::npos) {
                lastQuote = tline.find_last_of('"');
                if (lastQuote != string::npos && lastQuote > firstQuote)
                    val = tline.substr(firstQuote + 1, lastQuote - firstQuote - 1);
            }
            else {
                // резерв: взяти обрізану частину після '='
                val = trim(tline.substr(eq + 1));
            }

            // зберегти атрибут
            current.attrs[key] = val;

            if (key == "registered") {
                parseDate(val, current.year, current.month, current.day);
            }

            hasCurrent = true;
        }
    }

    // додати останній блок, якщо є
    if (hasCurrent) devices.push_back(current);
    return devices;
}

void createHTMLReport(const string& outFilename, vector<Device>& devices) {
    // Сортування у зворотному хронологічному порядку: найновіші першими
    sort(devices.begin(), devices.end(), [](const Device& a, const Device& b) {
        if (a.year != b.year) return a.year > b.year;
        if (a.month != b.month) return a.month > b.month;
        return a.day > b.day;
        });

    ofstream out(outFilename);
    if (!out.is_open()) {
        cerr << "Error creating HTML file: " << outFilename << endl;
        return;
    }

    out << "<!doctype html>\n<html lang=\"en\">\n<head>\n<meta charset=\"utf-8\">\n";
    out << "<title>Hardware Inventory Report</title>\n";
    out << "<style>body{font-family:Arial,Helvetica,sans-serif;} .device{border:1px solid #ccc;margin:10px;padding:10px;} .meta{color:#555;font-size:0.9em;}</style>\n";
    out << "</head>\n<body>\n";
    out << "<h1>Hardware Inventory Report</h1>\n";

    for (const auto& dev : devices) {
        out << "<div class=\"device\">\n";
        out << "<h2>" << dev.type;
        auto itId = dev.attrs.find("inventory_id");
        if (itId != dev.attrs.end()) out << " (ID: " << itId->second << ")";
        out << "</h2>\n";

        // показ зареєстрованої дати
        auto itReg = dev.attrs.find("registered");
        if (itReg != dev.attrs.end()) {
            out << "<div class=\"meta\">Registered: " << itReg->second << "</div>\n";
        }

        out << "<ul>\n";
        // Вивести кожен атрибут тільки один раз
        for (const auto& kv : dev.attrs) {
            // Уникання дублювання
            if (kv.first == "inventory_id" || kv.first == "registered") continue;
            out << "<li><strong>" << kv.first << "</strong>: " << kv.second << "</li>\n";
        }
        out << "</ul>\n";
        out << "</div>\n";
    }

    out << "</body>\n</html>\n";
    out.close();
    cout << "HTML report created: " << outFilename << endl;
}

int main() {
    const string inputFile = "hardware_inventory.txt";
    const string reportFile = "report.html";

    cout << "Reading inventory: " << inputFile << endl;
    auto devices = readInventoryFile(inputFile);
    if (devices.empty()) {
        cerr << "No devices found in inventory file." << endl;
        return 1;
    }

    createHTMLReport(reportFile, devices);
    return 0;
}
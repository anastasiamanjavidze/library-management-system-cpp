#define _CRT_SECURE_NO_WARNINGS
#include "Utils.h"
#include <iostream>
#include <ctime>

using namespace std;

int currentYear() {
    time_t t = time(0);
    tm* now = localtime(&t);
    return now->tm_year + 1900;
}

string todayString() {
    time_t t = time(nullptr);
    tm now = *localtime(&t);
    return to_string(now.tm_year + 1900) + "-" + to_string(now.tm_mon + 1) + "-" + to_string(now.tm_mday);
}

string readNonEmpty(const string& s) {
    string value;
    do {
        cout << s;
        getline(cin, value);
        if (value.empty()) cout << "Must input a value" << endl;
    } while (value.empty());
    return value;
}

int readPositiveInt(const string& s) {
    int value;
    while (true) {
        cout << s;
        cin >> value;
        if (cin && value > 0) {
            cin.ignore(10000, '\n');
            return value;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Enter a positive integer" << endl;
    }
}

int readYear(const string& s) {
    int value;
    while (true) {
        cout << s;
        cin >> value;
        if (cin && value >= 1450 && value <= currentYear()) {
            cin.ignore(10000, '\n');
            return value;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Year must be between 1450 and " << currentYear() << endl;
    }
}
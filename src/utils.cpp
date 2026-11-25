// utils.cpp
#include "utils.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <ctime>
#include <cctype>
#include <stdexcept>

using namespace std;

// ---------- Overloaded printLine (Lab 6) ----------
void printLine() { printLine('-', 60); }
void printLine(char symbol, int count) {
    for (int i = 0; i < count; i++) cout << symbol;
    cout << '\n';
}

// ---------- String helpers ----------
string trim(const string& s) {
    size_t start = 0, end = s.length();
    while (start < end && isspace(static_cast<unsigned char>(s[start]))) start++;
    while (end > start && isspace(static_cast<unsigned char>(s[end - 1]))) end--;
    return s.substr(start, end - start);
}

string toLower(const string& s) {
    string r = s;
    for (size_t i = 0; i < r.length(); i++) r[i] = static_cast<char>(tolower(static_cast<unsigned char>(r[i])));
    return r;
}

string sanitize(const string& s) {
    string r = s;
    for (size_t i = 0; i < r.length(); i++)
        if (r[i] == '|') r[i] = '/';
    return r;
}

// Splits "a|b|c" into out[]; returns the number of fields found (at most maxFields).
int splitFields(const string& line, char sep, string out[], int maxFields) {
    int count = 0;
    size_t start = 0;
    while (count < maxFields) {
        size_t pos = line.find(sep, start);
        if (pos == string::npos) {
            out[count++] = line.substr(start);
            break;
        }
        out[count++] = line.substr(start, pos - start);
        start = pos + 1;
    }
    return count;
}

bool parseInt(const string& s, int& value) {
    if (s.empty()) return false;
    try {
        size_t used = 0;
        int v = stoi(s, &used);
        if (used != s.length()) return false;       // trailing junk such as "12abc"
        value = v;
        return true;
    } catch (const exception&) {
        return false;                               // not a number / out of range
    }
}

bool parseDouble(const string& s, double& value) {
    if (s.empty()) return false;
    try {
        size_t used = 0;
        double v = stod(s, &used);
        if (used != s.length()) return false;
        value = v;
        return true;
    } catch (const exception&) {
        return false;
    }
}

bool isValidPhone(const string& s) {
    int digits = 0;
    for (size_t i = 0; i < s.length(); i++) {
        char c = s[i];
        if (isdigit(static_cast<unsigned char>(c))) digits++;
        else if (c != '+' && c != '-' && c != ' ') return false;
    }
    return digits >= 7 && digits <= 15;
}

// ---------- Validated input ----------
string readLine(const string& prompt) {
    cout << prompt;
    string s;
    if (!getline(cin, s)) throw InputClosed();
    return trim(s);
}

int readInt(const string& prompt, int minV, int maxV) {
    int value = 0;
    bool ok = false;
    do {
        string s = readLine(prompt);
        ok = parseInt(s, value) && value >= minV && value <= maxV;
        if (!ok) cout << "  ! Invalid input. Enter a whole number from " << minV << " to " << maxV << ".\n";
    } while (!ok);
    return value;
}

double readDouble(const string& prompt, double minV, double maxV) {
    double value = 0;
    bool ok = false;
    do {
        string s = readLine(prompt);
        ok = parseDouble(s, value) && value >= minV && value <= maxV;
        if (!ok) cout << "  ! Invalid input. Enter a number from " << minV << " to " << maxV << ".\n";
    } while (!ok);
    return value;
}

string readText(const string& prompt, int maxLen) {
    string s;
    while (true) {
        s = readLine(prompt);
        if (s.empty()) cout << "  ! This field cannot be empty.\n";
        else if (static_cast<int>(s.length()) > maxLen) cout << "  ! Too long (maximum " << maxLen << " characters).\n";
        else break;
    }
    return sanitize(s);
}

string readPhone(const string& prompt) {
    string s;
    while (true) {
        s = readLine(prompt);
        if (isValidPhone(s)) break;
        cout << "  ! Invalid phone. Use 7-15 digits (optional + - or spaces).\n";
    }
    return s;
}

bool readYesNo(const string& prompt) {
    while (true) {
        string s = toLower(readLine(prompt + " (y/n): "));
        if (s == "y" || s == "yes") return true;
        if (s == "n" || s == "no") return false;
        cout << "  ! Please answer y or n.\n";
    }
}

// ---------- Dates ----------
Date today() {
    time_t now = time(nullptr);
    tm* lt = localtime(&now);                       // pointer to library-owned struct
    Date d = { lt->tm_mday, lt->tm_mon + 1, lt->tm_year + 1900 };
    return d;
}

string dateToString(const Date& d) {
    if (d.year == 0) return "-";
    ostringstream out;
    out << setfill('0') << setw(2) << d.day << '-' << setw(2) << d.month << '-' << d.year;
    return out.str();
}

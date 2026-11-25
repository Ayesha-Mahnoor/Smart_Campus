// utils.h - Input validation, string helpers, overloaded print helpers (Labs 5, 6, 10)
#ifndef UTILS_H
#define UTILS_H

#include <string>
#include "structs.h"

struct InputClosed {};   // thrown when stdin reaches end-of-file

// Overloaded functions (Lab 6): same name, different parameter lists
void printLine();                        // 60 dashes
void printLine(char symbol, int count);  // custom line

// String helpers (Lab 10)
std::string trim(const std::string& s);
std::string toLower(const std::string& s);
std::string sanitize(const std::string& s);             // replaces '|' (file separator)
int         splitFields(const std::string& line, char sep, std::string out[], int maxFields);
bool        parseInt(const std::string& s, int& value);
bool        parseDouble(const std::string& s, double& value);
bool        isValidPhone(const std::string& s);

// Validated console input (Lab 3: do-while / while loops)
std::string readLine(const std::string& prompt);
int         readInt(const std::string& prompt, int minV, int maxV);
double      readDouble(const std::string& prompt, double minV, double maxV);
std::string readText(const std::string& prompt, int maxLen);
std::string readPhone(const std::string& prompt);
bool        readYesNo(const std::string& prompt);

// Dates
Date        today();
std::string dateToString(const Date& d);

#endif

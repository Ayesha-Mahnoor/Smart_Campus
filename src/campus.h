// campus.h - Core operations on requests and staff (Labs 2-6, 8, 9, 11-13)
#ifndef CAMPUS_H
#define CAMPUS_H

#include <string>
#include "structs.h"

// ----- Memory management (Lab 9) -----
void initCampus(Campus& c, int requestCapacity);   // allocates with new[]
void freeCampus(Campus& c);                        // releases with delete[]
void growRequests(Campus& c);
void growStaff(Campus& c);

// ----- Business rules -----
int    suggestPriority(int category);              // else-if ladder          (return + param)
int    slaHours(int priority);                     // switch                  (return + param)
bool   isEmergencyCategory(int category);
double estimateCost(int category);                 // overloaded (Lab 6)
double estimateCost(int category, int priority);   // overloaded (Lab 6)
int    urgencyScore(Request r);                    // by VALUE: works on a private copy

// ----- Recursion (Lab 6) -----
int    binarySearchRecursive(const Request* a, int low, int high, int id);
double totalCostRecursive(const Request* a, int n);

// ----- Lookup using pointers (Lab 9) -----
Request* findRequestById(Campus& c, int id);
Staff*   findStaffById(Campus& c, int id);
const Staff* findStaffById(const Campus& c, int id);
Staff*   pickBestStaff(Campus& c, int category);

// ----- Add / display / search / update / assign / close / summarise (Lab 13) -----
void addRequest(Campus& c);
void addStaff(Campus& c);
void displayRequest(const Request& r);                      // overloaded: table row
void displayRequest(const Request& r, const Campus& c);    // overloaded: full detail
void displayStaff(const Staff& s);
void displayAllRequests(const Campus& c);
void displayByPriority(const Campus& c);
void displayAllStaff(const Campus& c);

// Overloaded search (Lab 6): the compiler picks the version from the argument types
int  searchRecords(const Campus& c, int id);
int  searchRecords(const Campus& c, const std::string& keyword);
int  searchRecords(const Campus& c, int category, int priority);
void searchMenu(const Campus& c);

void updateRequestMenu(Campus& c);
bool assignStaffToRequest(Request& r, Staff& s);            // by REFERENCE: modifies both
void assignStaffMenu(Campus& c);
void closeRequestMenu(Campus& c);

void showCategories();
void demonstrateConcepts();

#endif

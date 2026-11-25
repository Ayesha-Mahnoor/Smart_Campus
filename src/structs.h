// structs.h - Core data types and constants (Labs 1, 11, 12)
#ifndef STRUCTS_H
#define STRUCTS_H

#include <string>

// ---------- Constants / one-dimensional lookup arrays (Lab 8) ----------
const int NUM_CATEGORIES = 5;
const int NUM_STATUSES   = 4;
const int NUM_PRIORITIES = 4;
const int MAX_ACTIVE_TASKS = 3;     // a staff member can hold at most 3 open jobs

enum Category { CAT_MAINTENANCE = 0, CAT_IT_EQUIPMENT, CAT_SECURITY, CAT_MEDICAL, CAT_FIRE };
enum Priority { PRI_LOW = 0, PRI_MEDIUM, PRI_HIGH, PRI_CRITICAL };
enum Status   { ST_OPEN = 0, ST_ASSIGNED, ST_IN_PROGRESS, ST_CLOSED };

const std::string CATEGORY_NAMES[NUM_CATEGORIES] =
    {"Maintenance", "IT/Equipment", "Security", "Medical", "Fire/Emergency"};
const std::string PRIORITY_NAMES[NUM_PRIORITIES] = {"Low", "Medium", "High", "Critical"};
const std::string STATUS_NAMES[NUM_STATUSES]     = {"Open", "Assigned", "In Progress", "Closed"};

// ---------- Structures (Lab 11) ----------
struct Date {
    int day;
    int month;
    int year;
};

// Nested structure (Lab 12): Contact is embedded inside Request and Staff
struct Contact {
    std::string name;
    std::string phone;
    std::string department;
};

struct Request {
    int         id;
    Contact     requester;          // nested structure
    int         category;           // index into CATEGORY_NAMES
    int         priority;           // index into PRIORITY_NAMES
    int         status;             // index into STATUS_NAMES
    std::string description;
    std::string location;
    int         assignedStaffId;    // 0 = nobody assigned
    Date        reported;           // nested structure
    Date        closed;             // all zero until closed
    double      estimatedCost;      // PKR
};

struct Staff {
    int     id;
    Contact info;                   // nested structure
    int     specialty;              // category this person handles
    int     activeTasks;
};

// The whole application state. Both arrays are allocated with new[] (Lab 9).
struct Campus {
    Request* requests;
    int      reqCount;
    int      reqCapacity;
    Staff*   staff;
    int      staffCount;
    int      staffCapacity;
    int      nextRequestId;
    int      nextStaffId;
};

#endif

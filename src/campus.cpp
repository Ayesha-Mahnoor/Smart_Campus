// campus.cpp
#include "campus.h"
#include "utils.h"
#include <iostream>
#include <iomanip>

using namespace std;

// =====================================================================
// Memory management (Lab 9)
// =====================================================================
void initCampus(Campus& c, int requestCapacity) {
    c.reqCapacity   = requestCapacity;                 // size chosen at runtime
    c.requests      = new Request[c.reqCapacity];
    c.reqCount      = 0;
    c.staffCapacity = 10;
    c.staff         = new Staff[c.staffCapacity];
    c.staffCount    = 0;
    c.nextRequestId = 1001;
    c.nextStaffId   = 1;
}

void freeCampus(Campus& c) {
    delete[] c.requests;
    delete[] c.staff;
    c.requests = nullptr;                              // avoid dangling pointers
    c.staff    = nullptr;
    c.reqCount = c.reqCapacity = c.staffCount = c.staffCapacity = 0;
}

void growRequests(Campus& c) {
    int newCap = c.reqCapacity * 2;
    Request* bigger = new Request[newCap];
    for (int i = 0; i < c.reqCount; i++) bigger[i] = c.requests[i];
    delete[] c.requests;
    c.requests = bigger;
    c.reqCapacity = newCap;
}

void growStaff(Campus& c) {
    int newCap = c.staffCapacity * 2;
    Staff* bigger = new Staff[newCap];
    for (int i = 0; i < c.staffCount; i++) bigger[i] = c.staff[i];
    delete[] c.staff;
    c.staff = bigger;
    c.staffCapacity = newCap;
}

// =====================================================================
// Business rules (Labs 1, 2, 5)
// =====================================================================
bool isEmergencyCategory(int category) {
    return category == CAT_MEDICAL || category == CAT_FIRE;
}

// Else-if ladder (Lab 2): default priority from the category
int suggestPriority(int category) {
    if (category == CAT_FIRE)         return PRI_CRITICAL;
    else if (category == CAT_MEDICAL) return PRI_CRITICAL;
    else if (category == CAT_SECURITY) return PRI_HIGH;
    else if (category == CAT_IT_EQUIPMENT) return PRI_MEDIUM;
    else return PRI_LOW;
}

// Switch (Lab 2): target response time in hours
int slaHours(int priority) {
    switch (priority) {
        case PRI_CRITICAL: return 1;
        case PRI_HIGH:     return 4;
        case PRI_MEDIUM:   return 24;
        default:           return 72;
    }
}

// Overloaded cost estimators (Lab 6). Arithmetic: base * multiplier (Lab 1)
double estimateCost(int category) {
    const double BASE[NUM_CATEGORIES] = {5000.0, 8000.0, 3000.0, 6000.0, 15000.0};
    return BASE[category];
}
double estimateCost(int category, int priority) {
    const double MULTIPLIER[NUM_PRIORITIES] = {1.0, 1.25, 1.5, 2.0};
    return estimateCost(category) * MULTIPLIER[priority];
}

// Pass by VALUE: the function adjusts the score on its own copy; the original
// record is never touched. Request is moderately small, so the copy is cheap.
int urgencyScore(Request r) {
    int score = (r.priority + 1) * 25;
    if (r.status == ST_OPEN) score += 10;      // unattended jobs rank higher
    r.priority = 0;                            // harmless: only the copy changes
    return score;
}

// =====================================================================
// Recursion (Lab 6)
// =====================================================================
// Binary search on the id-sorted array.
// Base cases: range empty (-1) or middle element matches.
// Recursive case: search the left or right half.
int binarySearchRecursive(const Request* a, int low, int high, int id) {
    if (low > high) return -1;
    int mid = low + (high - low) / 2;
    if (a[mid].id == id) return mid;
    if (id < a[mid].id) return binarySearchRecursive(a, low, mid - 1, id);
    return binarySearchRecursive(a, mid + 1, high, id);
}

// Sum of estimated costs. Base case: no records left. Recursive case: first + rest.
double totalCostRecursive(const Request* a, int n) {
    if (n == 0) return 0.0;
    return a[0].estimatedCost + totalCostRecursive(a + 1, n - 1);
}

// =====================================================================
// Lookup with pointers (Lab 9)
// =====================================================================
Request* findRequestById(Campus& c, int id) {
    int idx = binarySearchRecursive(c.requests, 0, c.reqCount - 1, id);
    if (idx < 0) return nullptr;
    return &c.requests[idx];
}

Staff* findStaffById(Campus& c, int id) {
    for (Staff* p = c.staff; p < c.staff + c.staffCount; p++)   // pointer traversal
        if (p->id == id) return p;
    return nullptr;
}

const Staff* findStaffById(const Campus& c, int id) {
    for (int i = 0; i < c.staffCount; i++)
        if (c.staff[i].id == id) return &c.staff[i];
    return nullptr;
}

// Least-loaded staff member of the right specialty who still has capacity.
Staff* pickBestStaff(Campus& c, int category) {
    Staff* best = nullptr;
    for (int i = 0; i < c.staffCount; i++) {
        Staff* s = &c.staff[i];
        if (s->specialty != category || s->activeTasks >= MAX_ACTIVE_TASKS) continue;
        if (best == nullptr || s->activeTasks < best->activeTasks) best = s;
    }
    return best;
}

// =====================================================================
// Display
// =====================================================================
void showCategories() {
    for (int i = 0; i < NUM_CATEGORIES; i++)
        cout << "  " << (i + 1) << ". " << CATEGORY_NAMES[i] << '\n';
}

// Table row; const reference = no copy and no modification
void displayRequest(const Request& r) {
    cout << left << setw(6) << r.id << setw(16) << CATEGORY_NAMES[r.category]
         << setw(10) << PRIORITY_NAMES[r.priority] << setw(13) << STATUS_NAMES[r.status]
         << setw(20) << r.location.substr(0, 18) << r.description.substr(0, 30) << '\n';
}

// Full detail, including the assigned staff member's name
void displayRequest(const Request& r, const Campus& c) {
    printLine('=', 60);
    cout << "Request #" << r.id << "   [" << PRIORITY_NAMES[r.priority] << " | " << STATUS_NAMES[r.status] << "]\n";
    printLine();
    cout << "Category    : " << CATEGORY_NAMES[r.category] << '\n'
         << "Description : " << r.description << '\n'
         << "Location    : " << r.location << '\n'
         << "Requester   : " << r.requester.name << " (" << r.requester.department << "), " << r.requester.phone << '\n'
         << "Reported    : " << dateToString(r.reported) << '\n'
         << "Closed      : " << dateToString(r.closed) << '\n'
         << "Target SLA  : " << slaHours(r.priority) << " hour(s)\n"
         << "Est. cost   : PKR " << fixed << setprecision(2) << r.estimatedCost << '\n';
    const Staff* s = (r.assignedStaffId != 0) ? findStaffById(c, r.assignedStaffId) : nullptr;
    cout << "Assigned to : " << (s ? s->info.name : string("Unassigned")) << '\n';
    printLine('=', 60);
}

void displayStaff(const Staff& s) {
    cout << left << setw(5) << s.id << setw(22) << s.info.name << setw(16) << CATEGORY_NAMES[s.specialty]
         << setw(16) << s.info.phone << s.activeTasks << "/" << MAX_ACTIVE_TASKS << '\n';
}

static void printRequestHeader() {
    cout << left << setw(6) << "ID" << setw(16) << "Category" << setw(10) << "Priority"
         << setw(13) << "Status" << setw(20) << "Location" << "Description" << '\n';
    printLine('-', 90);
}

void displayAllRequests(const Campus& c) {
    if (c.reqCount == 0) { cout << "No requests recorded yet.\n"; return; }
    printRequestHeader();
    for (int i = 0; i < c.reqCount; i++) displayRequest(c.requests[i]);
    cout << c.reqCount << " request(s).\n";
}

// Sorts an index array (allocated at runtime) by urgency, highest first.
// Nested loops (Lab 4): bubble sort.
void displayByPriority(const Campus& c) {
    if (c.reqCount == 0) { cout << "No requests recorded yet.\n"; return; }
    int* order = new int[c.reqCount];
    for (int i = 0; i < c.reqCount; i++) order[i] = i;
    for (int pass = 0; pass < c.reqCount - 1; pass++) {
        for (int j = 0; j < c.reqCount - 1 - pass; j++) {
            if (urgencyScore(c.requests[order[j]]) < urgencyScore(c.requests[order[j + 1]])) {
                int tmp = order[j]; order[j] = order[j + 1]; order[j + 1] = tmp;
            }
        }
    }
    printRequestHeader();
    for (int i = 0; i < c.reqCount; i++) {
        if (c.requests[order[i]].status != ST_CLOSED) displayRequest(c.requests[order[i]]);
    }
    delete[] order;                                   // released
}

void displayAllStaff(const Campus& c) {
    if (c.staffCount == 0) { cout << "No staff registered.\n"; return; }
    cout << left << setw(5) << "ID" << setw(22) << "Name" << setw(16) << "Specialty"
         << setw(16) << "Phone" << "Load\n";
    printLine();
    for (int i = 0; i < c.staffCount; i++) displayStaff(c.staff[i]);
}

// =====================================================================
// Add
// =====================================================================
void addRequest(Campus& c) {
    if (c.reqCount == c.reqCapacity) growRequests(c);
    Request r{};
    r.id = c.nextRequestId;

    cout << "\n--- Report a New Request (ID " << r.id << ") ---\n";
    r.requester.name       = readText("Requester name: ", 40);
    r.requester.phone      = readPhone("Requester phone: ");
    r.requester.department = readText("Department / block: ", 30);
    showCategories();
    r.category    = readInt("Category (1-5): ", 1, NUM_CATEGORIES) - 1;
    r.description = readText("Describe the problem: ", 120);
    r.location    = readText("Location (building/room): ", 40);

    int suggested = suggestPriority(r.category);
    cout << "Suggested priority: " << PRIORITY_NAMES[suggested] << '\n';
    int chosen = readInt("Priority 1=Low 2=Medium 3=High 4=Critical (0 = accept suggestion): ", 0, 4);

    // Nested decision (Lab 4): emergencies can never be filed below High
    if (chosen == 0) {
        r.priority = suggested;
    } else {
        r.priority = chosen - 1;
        if (isEmergencyCategory(r.category)) {
            if (r.priority < PRI_HIGH) {
                cout << "  Emergency category: priority raised to High.\n";
                r.priority = PRI_HIGH;
            }
        }
    }

    r.status          = ST_OPEN;
    r.assignedStaffId = 0;
    r.reported        = today();
    r.closed          = Date{0, 0, 0};
    r.estimatedCost   = estimateCost(r.category, r.priority);

    c.requests[c.reqCount++] = r;                    // ids ascend, so the array stays sorted
    c.nextRequestId++;
    cout << "Request #" << r.id << " saved. Target response: " << slaHours(r.priority) << " hour(s).\n";
}

void addStaff(Campus& c) {
    if (c.staffCount == c.staffCapacity) growStaff(c);
    Staff s{};
    s.id = c.nextStaffId;
    cout << "\n--- Register Staff Member (ID " << s.id << ") ---\n";
    s.info.name       = readText("Name: ", 40);
    s.info.phone      = readPhone("Phone: ");
    s.info.department = "Operations";
    showCategories();
    s.specialty   = readInt("Specialty (1-5): ", 1, NUM_CATEGORIES) - 1;
    s.activeTasks = 0;
    c.staff[c.staffCount++] = s;
    c.nextStaffId++;
    cout << "Staff member saved.\n";
}

// =====================================================================
// Search (overloaded - Lab 6)
// =====================================================================
int searchRecords(const Campus& c, int id) {
    int idx = binarySearchRecursive(c.requests, 0, c.reqCount - 1, id);
    if (idx >= 0) displayRequest(c.requests[idx], c);
    return idx >= 0 ? 1 : 0;
}

int searchRecords(const Campus& c, const string& keyword) {
    string needle = toLower(keyword);
    int found = 0;
    for (int i = 0; i < c.reqCount; i++) {
        string hay = toLower(c.requests[i].description + " " + c.requests[i].location + " " + c.requests[i].requester.name);
        if (hay.find(needle) != string::npos) {
            if (found == 0) printRequestHeader();
            displayRequest(c.requests[i]);
            found++;
        }
    }
    return found;
}

int searchRecords(const Campus& c, int category, int priority) {
    int found = 0;
    for (int i = 0; i < c.reqCount; i++) {
        if (c.requests[i].category == category && c.requests[i].priority == priority) {
            if (found == 0) printRequestHeader();
            displayRequest(c.requests[i]);
            found++;
        }
    }
    return found;
}

void searchMenu(const Campus& c) {
    cout << "\n--- Search ---\n1. By request ID\n2. By keyword\n3. By category + priority\n";
    int choice = readInt("Choice: ", 1, 3);
    int found = 0;
    switch (choice) {
        case 1: {
            int id = readInt("Request ID: ", 1, 999999);
            found = searchRecords(c, id);                  // int           -> version 1
            break;
        }
        case 2: {
            string kw = readText("Keyword: ", 40);
            found = searchRecords(c, kw);                  // string        -> version 2
            break;
        }
        default: {
            showCategories();
            int cat = readInt("Category (1-5): ", 1, NUM_CATEGORIES) - 1;
            int pri = readInt("Priority 1=Low .. 4=Critical: ", 1, NUM_PRIORITIES) - 1;
            found = searchRecords(c, cat, pri);            // int, int      -> version 3
        }
    }
    if (found == 0) cout << "No matching records.\n";
}

// =====================================================================
// Update / assign / close
// =====================================================================
bool assignStaffToRequest(Request& r, Staff& s) {
    if (s.activeTasks >= MAX_ACTIVE_TASKS) return false;
    r.assignedStaffId = s.id;
    r.status = ST_ASSIGNED;
    s.activeTasks++;
    return true;
}

void assignStaffMenu(Campus& c) {
    int id = readInt("Request ID to assign: ", 1, 999999);
    Request* r = findRequestById(c, id);
    if (r == nullptr) { cout << "  ! No request with ID " << id << ".\n"; return; }
    if (r->status == ST_CLOSED) { cout << "  ! Request is already closed.\n"; return; }
    if (r->assignedStaffId != 0) { cout << "  ! Already assigned to staff #" << r->assignedStaffId << ".\n"; return; }

    cout << "1. Auto-assign best " << CATEGORY_NAMES[r->category] << " staff\n2. Choose staff manually\n";
    int mode = readInt("Choice: ", 1, 2);
    Staff* chosen = nullptr;
    if (mode == 1) {
        chosen = pickBestStaff(c, r->category);
        if (chosen == nullptr) { cout << "  ! No available " << CATEGORY_NAMES[r->category] << " staff (all busy or none registered).\n"; return; }
    } else {
        displayAllStaff(c);
        int sid = readInt("Staff ID: ", 1, 999999);
        chosen = findStaffById(c, sid);
        if (chosen == nullptr) { cout << "  ! No staff with ID " << sid << ".\n"; return; }
    }
    if (assignStaffToRequest(*r, *chosen)) cout << "Request #" << r->id << " assigned to " << chosen->info.name << ".\n";
    else cout << "  ! " << chosen->info.name << " is at full capacity (" << MAX_ACTIVE_TASKS << " jobs).\n";
}

void updateRequestMenu(Campus& c) {
    int id = readInt("Request ID to update: ", 1, 999999);
    Request* r = findRequestById(c, id);
    if (r == nullptr) { cout << "  ! No request with ID " << id << ".\n"; return; }
    if (r->status == ST_CLOSED) { cout << "  ! Closed requests cannot be edited.\n"; return; }

    cout << "1. Mark In Progress\n2. Put back to Assigned (on hold)\n3. Change priority\n4. Edit description\n";
    int choice = readInt("Choice: ", 1, 4);
    switch (choice) {
        case 1:
            if (r->assignedStaffId == 0) cout << "  ! Assign staff first.\n";
            else { r->status = ST_IN_PROGRESS; cout << "Status: In Progress.\n"; }
            break;
        case 2:
            if (r->status != ST_IN_PROGRESS) cout << "  ! Only In-Progress requests can be put on hold.\n";
            else { r->status = ST_ASSIGNED; cout << "Status: Assigned.\n"; }
            break;
        case 3: {
            int p = readInt("New priority 1=Low .. 4=Critical: ", 1, NUM_PRIORITIES) - 1;
            if (isEmergencyCategory(r->category) && p < PRI_HIGH) cout << "  ! Emergency requests must stay High or Critical.\n";
            else { r->priority = p; r->estimatedCost = estimateCost(r->category, p); cout << "Priority updated.\n"; }
            break;
        }
        default:
            r->description = readText("New description: ", 120);
            cout << "Description updated.\n";
    }
}

void closeRequestMenu(Campus& c) {
    int id = readInt("Request ID to close: ", 1, 999999);
    Request* r = findRequestById(c, id);
    if (r == nullptr) { cout << "  ! No request with ID " << id << ".\n"; return; }
    if (r->status == ST_CLOSED) { cout << "  ! Already closed.\n"; return; }
    displayRequest(*r, c);
    if (!readYesNo("Close this request")) { cout << "Cancelled.\n"; return; }
    if (r->assignedStaffId != 0) {
        Staff* s = findStaffById(c, r->assignedStaffId);
        if (s != nullptr && s->activeTasks > 0) s->activeTasks--;   // free the worker
    }
    r->status = ST_CLOSED;
    r->closed = today();
    cout << "Request #" << r->id << " closed.\n";
}

// =====================================================================
// Viva helper: shows how the compiler resolves overloaded calls (Lab 6)
// =====================================================================
void demonstrateConcepts() {
    cout << "\n--- Overload demo ---\n";
    printLine();                                  // printLine()
    printLine('*', 20);                           // printLine(char,int)
    cout << "estimateCost(CAT_FIRE)            = " << estimateCost(CAT_FIRE) << "   -> 1-argument version\n";
    cout << "estimateCost(CAT_FIRE, PRI_HIGH)  = " << estimateCost(CAT_FIRE, PRI_HIGH) << "   -> 2-argument version\n";
    cout << "The compiler chooses by counting and matching argument types at compile time.\n";

    cout << "\n--- Recursion demo ---\n";
    Request sample[4] = {};
    for (int i = 0; i < 4; i++) { sample[i].id = 10 * (i + 1); sample[i].estimatedCost = 1000.0 * (i + 1); }
    cout << "totalCostRecursive over {1000,2000,3000,4000} = " << totalCostRecursive(sample, 4) << '\n';
    cout << "binarySearchRecursive for id 30 -> index " << binarySearchRecursive(sample, 0, 3, 30) << '\n';
    cout << "binarySearchRecursive for id 99 -> " << binarySearchRecursive(sample, 0, 3, 99) << " (base case: not found)\n";
}

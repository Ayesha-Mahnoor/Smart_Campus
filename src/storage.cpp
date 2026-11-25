// storage.cpp - pipe-delimited text files, one record per line, '#' lines are comments
#include "storage.h"
#include "utils.h"
#include "campus.h"
#include <fstream>
#include <iostream>
#include <iomanip>

using namespace std;

static const int REQUEST_FIELDS = 17;
static const int STAFF_FIELDS   = 7;

static bool validDate(int d, int m, int y) {
    if (d == 0 && m == 0 && y == 0) return true;      // "not closed yet"
    return d >= 1 && d <= 31 && m >= 1 && m <= 12 && y >= 2000 && y <= 2100;
}

// Parses one request line into r. Returns false if anything is invalid.
static bool parseRequest(const string& line, Request& r) {
    string f[REQUEST_FIELDS];
    if (splitFields(line, '|', f, REQUEST_FIELDS) != REQUEST_FIELDS) return false;
    int rd, rm, ry, cd, cm, cy;
    if (!parseInt(f[0], r.id) || r.id < 1) return false;
    r.requester.name = f[1]; r.requester.phone = f[2]; r.requester.department = f[3];
    if (!parseInt(f[4], r.category) || r.category < 0 || r.category >= NUM_CATEGORIES) return false;
    if (!parseInt(f[5], r.priority) || r.priority < 0 || r.priority >= NUM_PRIORITIES) return false;
    if (!parseInt(f[6], r.status)   || r.status   < 0 || r.status   >= NUM_STATUSES)   return false;
    r.description = f[7]; r.location = f[8];
    if (r.requester.name.empty() || r.description.empty()) return false;
    if (!parseInt(f[9], r.assignedStaffId) || r.assignedStaffId < 0) return false;
    if (!parseInt(f[10], rd) || !parseInt(f[11], rm) || !parseInt(f[12], ry)) return false;
    if (!parseInt(f[13], cd) || !parseInt(f[14], cm) || !parseInt(f[15], cy)) return false;
    if (!validDate(rd, rm, ry) || !validDate(cd, cm, cy)) return false;
    if (!parseDouble(f[16], r.estimatedCost) || r.estimatedCost < 0) return false;
    r.reported = Date{rd, rm, ry};
    r.closed   = Date{cd, cm, cy};
    return true;
}

static bool parseStaff(const string& line, Staff& s) {
    string f[STAFF_FIELDS];
    if (splitFields(line, '|', f, STAFF_FIELDS) != STAFF_FIELDS) return false;
    if (!parseInt(f[0], s.id) || s.id < 1) return false;
    s.info.name = f[1]; s.info.phone = f[2]; s.info.department = f[3];
    if (s.info.name.empty()) return false;
    if (!parseInt(f[4], s.specialty) || s.specialty < 0 || s.specialty >= NUM_CATEGORIES) return false;
    if (!parseInt(f[5], s.activeTasks) || s.activeTasks < 0 || s.activeTasks > MAX_ACTIVE_TASKS) return false;
    return true;   // f[6] is reserved for future use
}

bool loadRequests(Campus& c, const string& path, int& skipped) {
    skipped = 0;
    ifstream in(path);
    if (!in) return false;                            // missing file
    string line;
    while (getline(in, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;
        Request r{};
        if (!parseRequest(line, r)) { skipped++; continue; }

        // duplicate-ID check (linear scan) and sorted insertion (insertion sort step)
        bool duplicate = false;
        for (int i = 0; i < c.reqCount; i++) if (c.requests[i].id == r.id) duplicate = true;
        if (duplicate) { skipped++; continue; }

        if (c.reqCount == c.reqCapacity) growRequests(c);
        int pos = c.reqCount;
        while (pos > 0 && c.requests[pos - 1].id > r.id) { c.requests[pos] = c.requests[pos - 1]; pos--; }
        c.requests[pos] = r;
        c.reqCount++;
        if (r.id >= c.nextRequestId) c.nextRequestId = r.id + 1;
    }
    return true;
}

bool loadStaff(Campus& c, const string& path, int& skipped) {
    skipped = 0;
    ifstream in(path);
    if (!in) return false;
    string line;
    while (getline(in, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;
        Staff s{};
        if (!parseStaff(line, s)) { skipped++; continue; }
        bool duplicate = false;
        for (int i = 0; i < c.staffCount; i++) if (c.staff[i].id == s.id) duplicate = true;
        if (duplicate) { skipped++; continue; }
        if (c.staffCount == c.staffCapacity) growStaff(c);
        c.staff[c.staffCount++] = s;
        if (s.id >= c.nextStaffId) c.nextStaffId = s.id + 1;
    }
    return true;
}

bool saveRequests(const Campus& c, const string& path) {
    ofstream out(path);
    if (!out) return false;
    out << "# id|name|phone|department|category|priority|status|description|location|staffId|repD|repM|repY|clsD|clsM|clsY|cost\n";
    for (int i = 0; i < c.reqCount; i++) {
        const Request& r = c.requests[i];
        out << r.id << '|' << r.requester.name << '|' << r.requester.phone << '|' << r.requester.department << '|'
            << r.category << '|' << r.priority << '|' << r.status << '|' << r.description << '|' << r.location << '|'
            << r.assignedStaffId << '|' << r.reported.day << '|' << r.reported.month << '|' << r.reported.year << '|'
            << r.closed.day << '|' << r.closed.month << '|' << r.closed.year << '|'
            << fixed << setprecision(2) << r.estimatedCost << '\n';
    }
    return out.good();
}

bool saveStaff(const Campus& c, const string& path) {
    ofstream out(path);
    if (!out) return false;
    out << "# id|name|phone|department|specialty|activeTasks|reserved\n";
    for (int i = 0; i < c.staffCount; i++) {
        const Staff& s = c.staff[i];
        out << s.id << '|' << s.info.name << '|' << s.info.phone << '|' << s.info.department << '|'
            << s.specialty << '|' << s.activeTasks << "|0\n";
    }
    return out.good();
}

void seedDefaultStaff(Campus& c) {
    const char* names[NUM_CATEGORIES]  = {"Bilal Ahmed", "Sana Iqbal", "Kamran Shah", "Dr. Hina Malik", "Tariq Mehmood"};
    const char* phones[NUM_CATEGORIES] = {"0300-1111111", "0300-2222222", "0300-3333333", "0300-4444444", "0300-5555555"};
    for (int i = 0; i < NUM_CATEGORIES; i++) {
        if (c.staffCount == c.staffCapacity) growStaff(c);
        Staff s{};
        s.id = c.nextStaffId++;
        s.info = Contact{names[i], phones[i], "Operations"};
        s.specialty = i;
        s.activeTasks = 0;
        c.staff[c.staffCount++] = s;
    }
}

// Cross-checks the two files after loading. Fixes dangling staff references and
// recomputes each worker's load from the requests. Returns the number of repairs.
int reconcileData(Campus& c) {
    int fixes = 0;
    for (int i = 0; i < c.staffCount; i++) c.staff[i].activeTasks = 0;
    for (int i = 0; i < c.reqCount; i++) {
        Request& r = c.requests[i];
        if (r.assignedStaffId == 0) continue;
        Staff* s = findStaffById(c, r.assignedStaffId);
        if (s == nullptr) {
            r.assignedStaffId = 0;
            if (r.status == ST_ASSIGNED || r.status == ST_IN_PROGRESS) r.status = ST_OPEN;
            fixes++;
        } else if (r.status != ST_CLOSED) {
            s->activeTasks++;
        }
    }
    return fixes;
}

// main.cpp - Smart Campus Operations and Emergency Response Management System
// Bahria University - Computer Programming Lab (CSL-113) CEA, Fall 2026
#include <iostream>
#include <filesystem>
#include "structs.h"
#include "utils.h"
#include "campus.h"
#include "storage.h"
#include "reports.h"

using namespace std;

const string REQUESTS_FILE = "data/requests.txt";
const string STAFF_FILE    = "data/staff.txt";
const string REPORT_FILE   = "reports/summary_report.txt";

// ----- The four function categories (Lab 5) -----
void printBanner() {                                    // 1. no parameters, no return value
    printLine('=', 60);
    cout << "  SMART CAMPUS OPERATIONS & EMERGENCY RESPONSE SYSTEM\n";
    printLine('=', 60);
}

void printSaveStatus(const string& what, bool ok) {     // 2. parameters, no return value
    cout << (ok ? "  Saved " : "  ! FAILED to save ") << what << (ok ? ".\n" : " (check folder permissions).\n");
}

int readMenuChoice() {                                  // 3. no parameters, return value
    cout << "\n 1. Report new request        6. Close request\n"
         << " 2. View all requests          7. Register / view staff\n"
         << " 3. View open by priority      8. Summary report\n"
         << " 4. Search requests            9. Save now\n"
         << " 5. Update request            10. Assign staff\n"
         << "11. Concept demo (overloads, recursion)    0. Save and exit\n";
    return readInt("Select option: ", 0, 11);
}

bool saveAll(const Campus& c) {                         // 4. parameters, return value
    filesystem::create_directories("data");
    bool a = saveRequests(c, REQUESTS_FILE);
    bool b = saveStaff(c, STAFF_FILE);
    printSaveStatus("requests", a);
    printSaveStatus("staff", b);
    return a && b;
}

void staffMenu(Campus& c) {
    cout << "\n1. Register staff member\n2. List staff\n";
    int choice = readInt("Choice: ", 1, 2);
    if (choice == 1) addStaff(c);
    else displayAllStaff(c);
}

void loadAll(Campus& c) {
    int skipped = 0;
    if (!loadStaff(c, STAFF_FILE, skipped)) {
        cout << "  Staff file not found - loading default team.\n";
        seedDefaultStaff(c);
    } else if (skipped > 0) {
        cout << "  Warning: " << skipped << " invalid staff line(s) ignored.\n";
    }
    if (!loadRequests(c, REQUESTS_FILE, skipped)) cout << "  Request file not found - starting with an empty record set.\n";
    else if (skipped > 0) cout << "  Warning: " << skipped << " invalid/duplicate request line(s) ignored.\n";
    int fixes = reconcileData(c);
    if (fixes > 0) cout << "  Repaired " << fixes << " request(s) pointing to unknown staff.\n";
    cout << "  Loaded " << c.reqCount << " request(s) and " << c.staffCount << " staff member(s).\n";
}

int main() {
    printBanner();
    Campus campus{};
    int choice = -1;
    try {
        // Memory for the request collection is sized at runtime (Lab 9)
        int capacity = readInt("Planned maximum number of requests (10-5000; grows if exceeded): ", 10, 5000);
        initCampus(campus, capacity);
        loadAll(campus);

        do {
            choice = readMenuChoice();
            switch (choice) {
                case 1:  addRequest(campus);          break;
                case 2:  displayAllRequests(campus);  break;
                case 3:  displayByPriority(campus);   break;
                case 4:  searchMenu(campus);          break;
                case 5:  updateRequestMenu(campus);   break;
                case 6:  closeRequestMenu(campus);    break;
                case 7:  staffMenu(campus);           break;
                case 8:
                    showSummary(campus);
                    filesystem::create_directories("reports");
                    printSaveStatus("report to " + REPORT_FILE, saveSummaryReport(campus, REPORT_FILE));
                    break;
                case 9:  saveAll(campus);             break;
                case 10: assignStaffMenu(campus);     break;
                case 11: demonstrateConcepts();       break;
                default: break;
            }
        } while (choice != 0);
        cout << "Saving data...\n";
        saveAll(campus);
    } catch (const InputClosed&) {
        cout << "\nInput closed - saving data before exit.\n";
        if (campus.requests != nullptr) saveAll(campus);
    }
    freeCampus(campus);
    cout << "Goodbye.\n";
    return 0;
}

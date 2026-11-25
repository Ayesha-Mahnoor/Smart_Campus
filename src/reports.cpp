// reports.cpp
#include "reports.h"
#include "campus.h"
#include "utils.h"
#include <iostream>
#include <iomanip>
#include <fstream>

using namespace std;

// Two-dimensional array (Lab 8) filled with nested loops (Lab 4)
void buildStatistics(const Campus& c, int matrix[NUM_CATEGORIES][NUM_STATUSES], int priorityTotals[NUM_PRIORITIES]) {
    for (int cat = 0; cat < NUM_CATEGORIES; cat++)
        for (int st = 0; st < NUM_STATUSES; st++)
            matrix[cat][st] = 0;
    for (int p = 0; p < NUM_PRIORITIES; p++) priorityTotals[p] = 0;

    for (int i = 0; i < c.reqCount; i++) {
        matrix[c.requests[i].category][c.requests[i].status]++;
        priorityTotals[c.requests[i].priority]++;
    }
}

static string line(char ch, int n) { return string(n, ch); }

void writeSummary(ostream& out, const Campus& c) {
    int matrix[NUM_CATEGORIES][NUM_STATUSES];
    int priorityTotals[NUM_PRIORITIES];
    buildStatistics(c, matrix, priorityTotals);

    out << line('=', 64) << "\n  SMART CAMPUS - OPERATIONS SUMMARY REPORT   (" << dateToString(today()) << ")\n"
        << line('=', 64) << "\n\n1. Requests by category and status\n";
    out << left << setw(16) << "Category";
    for (int st = 0; st < NUM_STATUSES; st++) out << setw(13) << STATUS_NAMES[st];
    out << "Total\n" << line('-', 64) << '\n';

    int columnTotals[NUM_STATUSES] = {0, 0, 0, 0};
    for (int cat = 0; cat < NUM_CATEGORIES; cat++) {            // nested loops
        int rowTotal = 0;
        out << left << setw(16) << CATEGORY_NAMES[cat];
        for (int st = 0; st < NUM_STATUSES; st++) {
            out << setw(13) << matrix[cat][st];
            rowTotal += matrix[cat][st];
            columnTotals[st] += matrix[cat][st];
        }
        out << rowTotal << '\n';
    }
    out << line('-', 64) << '\n' << left << setw(16) << "Total";
    for (int st = 0; st < NUM_STATUSES; st++) out << setw(13) << columnTotals[st];
    out << c.reqCount << "\n\n";

    out << "2. Requests by priority\n";
    for (int p = NUM_PRIORITIES - 1; p >= 0; p--)
        out << "   " << left << setw(10) << PRIORITY_NAMES[p] << priorityTotals[p] << '\n';

    out << "\n3. Key figures\n";
    int unresolved = c.reqCount - columnTotals[ST_CLOSED];
    int unassignedCritical = 0;
    for (int i = 0; i < c.reqCount; i++)
        if (c.requests[i].priority == PRI_CRITICAL && c.requests[i].status == ST_OPEN) unassignedCritical++;
    double totalCost = totalCostRecursive(c.requests, c.reqCount);   // recursion
    double resolvedPct = (c.reqCount > 0) ? 100.0 * columnTotals[ST_CLOSED] / c.reqCount : 0.0;
    out << fixed << setprecision(2)
        << "   Unresolved requests          : " << unresolved << '\n'
        << "   Critical requests still open : " << unassignedCritical << '\n'
        << "   Resolution rate              : " << resolvedPct << " %\n"
        << "   Total estimated cost         : PKR " << totalCost << '\n'
        << "   Average cost per request     : PKR " << (c.reqCount > 0 ? totalCost / c.reqCount : 0.0) << '\n';

    out << "\n4. Staff workload\n";
    if (c.staffCount == 0) out << "   (no staff registered)\n";
    for (int i = 0; i < c.staffCount; i++)
        out << "   " << left << setw(22) << c.staff[i].info.name << setw(16) << CATEGORY_NAMES[c.staff[i].specialty]
            << c.staff[i].activeTasks << "/" << MAX_ACTIVE_TASKS << " active\n";
    out << line('=', 64) << '\n';
}

void showSummary(const Campus& c) { writeSummary(cout, c); }

bool saveSummaryReport(const Campus& c, const string& path) {
    ofstream out(path);
    if (!out) return false;
    writeSummary(out, c);
    return out.good();
}

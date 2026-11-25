// reports.h - Statistics and summary reports (Labs 4, 8, 10)
#ifndef REPORTS_H
#define REPORTS_H
#include <string>
#include <ostream>
#include "structs.h"

// Fills the 2-D category-by-status matrix and the 1-D priority totals.
void buildStatistics(const Campus& c, int matrix[NUM_CATEGORIES][NUM_STATUSES], int priorityTotals[NUM_PRIORITIES]);
void writeSummary(std::ostream& out, const Campus& c);   // same code prints to screen or file
void showSummary(const Campus& c);
bool saveSummaryReport(const Campus& c, const std::string& path);
#endif

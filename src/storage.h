// storage.h - File persistence (Lab 10)
#ifndef STORAGE_H
#define STORAGE_H
#include <string>
#include "structs.h"

// Return false when the file is missing/unreadable. skipped = number of bad lines ignored.
bool loadRequests(Campus& c, const std::string& path, int& skipped);
bool loadStaff(Campus& c, const std::string& path, int& skipped);
bool saveRequests(const Campus& c, const std::string& path);
bool saveStaff(const Campus& c, const std::string& path);
void seedDefaultStaff(Campus& c);       // used when no staff file exists yet
int  reconcileData(Campus& c);         // repairs dangling staff ids, recomputes loads
#endif

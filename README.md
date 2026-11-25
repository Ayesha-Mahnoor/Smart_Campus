# Smart Campus Operations and Emergency Response Management System (SC-ERS)

Repository: https://github.com/Ayesha-Mahnoor/Smart_Campus

A menu-driven C++ application that records campus incidents (maintenance, IT, security, medical, fire), prioritises them, assigns staff, tracks status until closure and produces summary reports. All data is stored in text files so it survives between runs.

**Course:** Computer Programming Lab (CSL-113) - Complex Engineering Activity, Fall 2026
**University:** Bahria University, H-11 Campus, Islamabad - BS RIS, Section A
**Instructor:** Engr. Umamah Binte Mussadaq

## Group members

| Name | Enrollment No. | GitHub |
|------|----------------|--------|
| Ayesha Mahnoor | 09-239262-056 | `Ayesha-Mahnoor` |

## Features

- Report requests in 5 categories with automatic priority suggestion; Medical/Fire can never be filed below *High*
- View all requests, or open requests ordered by urgency
- Search by ID (recursive binary search), keyword (case-insensitive) or category + priority (overloaded `searchRecords`)
- Assign staff automatically (least-loaded specialist) or manually; max 3 active jobs per person
- Update priority/status/description, close requests (frees the staff member)
- Summary report: category x status matrix, priority totals, resolution rate, total/average cost, staff workload (screen + `reports/summary_report.txt`)
- Persistent storage with validation: bad, duplicate or missing-file cases are handled without crashing
- Option 11 demonstrates function overloading and recursion for the viva

## Tools used

C++17, g++ (GCC/MinGW), Make (optional), Git/GitHub, Graphviz (flowcharts), Bash (tests), AddressSanitizer/UBSan.

## Build and run

Run all commands from the project root (the program reads `data/` relative to the current folder).

```bash
# with make
make && ./campus

# or without make (e.g. Git Bash on Windows)
g++ -std=c++17 -Wall -Wextra src/*.cpp -o campus
./campus
```

## Run the tests

```bash
bash tests/run_tests.sh      # 35 checks: normal, boundary and error cases
```
Output of every scenario is saved in `tests/results/`.

## Project structure

```
src/
  structs.h      constants, enums, Date / Contact / Request / Staff / Campus structures
  utils.h/.cpp   validated input, string helpers, overloaded printLine, dates
  campus.h/.cpp  add/display/search/update/assign/close, recursion, overloading, dynamic memory
  storage.h/.cpp file load/save, per-line validation, data reconciliation
  reports.h/.cpp 2-D statistics matrix and summary report
  main.cpp       start-up, menu loop, shutdown
data/            requests.txt, staff.txt  (persistent data; sample records included)
reports/         generated summary report (+ sample_summary_report.txt)
tests/           run_tests.sh and saved results
docs/            proposal (docx/pdf), flowcharts, sample_run.txt
```

## Data files

Pipe-separated text, one record per line, `#` starts a comment.

- `data/requests.txt` (17 fields): `id|name|phone|department|category|priority|status|description|location|staffId|repD|repM|repY|clsD|clsM|clsY|cost`
- `data/staff.txt` (7 fields): `id|name|phone|department|specialty|activeTasks|reserved`
- Categories 0-4: Maintenance, IT/Equipment, Security, Medical, Fire/Emergency. Priorities 0-3: Low..Critical. Status 0-3: Open, Assigned, In Progress, Closed.

## Lab journal coverage

| Lab | Concept | Where |
|-----|---------|-------|
| 1 | Program structure, types, arithmetic | `estimateCost`, `writeSummary` (percentages, averages) |
| 2 | if / else-if / nested if / switch | `suggestPriority`, `slaHours`, `addRequest`, `updateRequestMenu` |
| 3 | for / while / do-while | `main` menu loop, `readInt`, `loadRequests` |
| 4 | Nested decisions and loops | `addRequest` escalation, `buildStatistics`, `writeSummary`, `displayByPriority` |
| 5 | Four function types | `printBanner`, `printSaveStatus`, `readMenuChoice`, `saveAll` (main.cpp) |
| 6 | Recursion and overloading | `binarySearchRecursive`, `totalCostRecursive`; `estimateCost`, `searchRecords`, `printLine`, `displayRequest` |
| 7 | Open-ended integration | assign-staff feature (`assignStaffMenu`) |
| 8 | 1-D / 2-D arrays | `CATEGORY_NAMES[]`, `matrix[5][4]`, `priorityTotals[4]` |
| 9 | Pointers, dynamic memory | `initCampus`, `growRequests`, `freeCampus`, `findRequestById`, `displayByPriority` |
| 10 | String class, file I/O | `utils.cpp`, `storage.cpp` |
| 11 | Structures | `Request`, `Staff`, `Date`, `Campus` |
| 12 | Nested structures | `Contact` inside `Request`/`Staff`; `Date` inside `Request` |
| 13 | Passing structures | `const Request&` (display), `Request&`/`Staff&` (assign), `Request` by value (`urgencyScore`) |

### Why each parameter-passing style
- **const reference** (`displayRequest`, `writeSummary`): avoids copying and guarantees no change.
- **reference / pointer** (`assignStaffToRequest`, `updateRequestMenu`, `Campus&`): the function must modify the caller's data.
- **value** (`urgencyScore`): the function works on a private copy so the stored record can never be altered by accident.

## Limitations / future work
Single-user console program without login; text files rather than a database; no notifications; sorting is O(n^2) (fine for campus-sized data).

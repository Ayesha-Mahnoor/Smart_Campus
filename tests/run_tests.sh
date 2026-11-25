#!/usr/bin/env bash
# Automated test suite: feeds scripted keyboard input to the program and checks the output.
# Run from the project root:  bash tests/run_tests.sh
BIN="${BIN:-./campus}"
ROOT="$(pwd)"
RESULTS="$ROOT/tests/results"
mkdir -p "$RESULTS"
pass=0; fail=0

# run <test-name> <input-text> [fresh|sample]   -> output in $RESULTS/<name>.txt, workspace in $WORK
run() {
    name="$1"; input="$2"; mode="${3:-fresh}"
    WORK="$(mktemp -d)"
    mkdir -p "$WORK/data" "$WORK/reports"
    if [ "$mode" = "sample" ]; then cp "$ROOT"/data/*.txt "$WORK/data/"; fi
    ( cd "$WORK" && printf "%b" "$input" | "$ROOT/$BIN" > "$RESULTS/$name.txt" 2>&1 )
}
expect() {   # expect <test> <regex> <description>
    if grep -Eq "$2" "$RESULTS/$1.txt"; then echo "PASS  $1: $3"; pass=$((pass+1));
    else echo "FAIL  $1: $3"; fail=$((fail+1)); fi
}
expect_file() {   # expect_file <path> <regex> <description>
    if grep -Eq "$2" "$1"; then echo "PASS  $3"; pass=$((pass+1)); else echo "FAIL  $3"; fail=$((fail+1)); fi
}

# ---------------- NORMAL CASES ----------------
# N1: full life-cycle on a fresh system (no data files => default staff seeded)
run N1 "10\n1\nOmar Farooq\n0300-9876543\nCS Dept\n5\nSmoke in lab\nLab 2\n0\n2\n10\n1001\n1\n5\n1001\n1\n6\n1001\ny\n8\n0\n"
expect N1 "Staff file not found - loading default team" "missing staff file handled, defaults seeded"
expect N1 "Request #1001 saved. Target response: 1 hour" "critical SLA is 1 hour"
expect N1 "Request #1001 assigned to Tariq Mehmood" "auto-assign picks Fire specialist"
expect N1 "Status: In Progress" "status update works"
expect N1 "Request #1001 closed" "close request works"
expect N1 "SMART CAMPUS - OPERATIONS SUMMARY REPORT" "summary report shown"
expect_file "$WORK/data/requests.txt" "^1001\|Omar Farooq" "requests persisted to file"
expect_file "$WORK/reports/summary_report.txt" "Resolution rate" "report written to file"

# N2: persistence - reload sample data and view it
run N2 "10\n2\n0\n" sample
expect N2 "Loaded 6 request\(s\) and 6 staff" "sample data loads"
expect N2 "Broken lock on server room|Broken lock" "records are listed"

# N3: priority view puts critical items first (1005 medical critical open before 1006 low)
run N3 "10\n3\n0\n" sample
first=$(grep -n "^1005" "$RESULTS/N3.txt" | head -1 | cut -d: -f1)
last=$(grep -n "^1006" "$RESULTS/N3.txt" | head -1 | cut -d: -f1)
if [ -n "$first" ] && [ -n "$last" ] && [ "$first" -lt "$last" ]; then echo "PASS  N3: urgency ordering"; pass=$((pass+1)); else echo "FAIL  N3: urgency ordering"; fail=$((fail+1)); fi

# N4: all three overloaded searches
run N4 "10\n4\n1\n1003\n4\n2\nprojector\n4\n3\n1\n1\n0\n" sample
expect N4 "Request #1003" "search by ID (recursive binary search)"
expect N4 "Projector not turning on" "search by keyword (case-insensitive)"
expect N4 "Broken window|Leaking tap|No matching" "search by category+priority"

# N5: concept demo
run N5 "10\n11\n0\n"
expect N5 "totalCostRecursive over .* = 10000" "recursive sum correct"
expect N5 "binarySearchRecursive for id 99 -> -1" "recursion base case (not found)"

# ---------------- BOUNDARY CASES ----------------
# B1: capacity boundaries 9 (reject), 10 (accept)
run B1 "9\n10\n0\n"
expect B1 "Enter a whole number from 10 to 5000" "capacity 9 rejected"
expect B1 "Goodbye" "capacity 10 accepted"

# B2: description of exactly 120 chars accepted, 121 rejected
d120=$(printf 'x%.0s' $(seq 1 120)); d121=$(printf 'x%.0s' $(seq 1 121))
run B2 "10\n1\nAmna\n0300-1234567\nPhysics\n1\n${d121}\n${d120}\nRoom 1\n1\n0\n"
expect B2 "Too long \(maximum 120" "121-char description rejected"
expect B2 "Request #1001 saved" "120-char description accepted"

# B3: priority boundaries 0 and 4, menu boundaries 0 and 11
run B3 "10\n1\nA\n0300-1234567\nD\n1\nTest\nR\n4\n0\n"
expect B3 "Request #1001 saved. Target response: 1 hour" "priority 4 (Critical) accepted"

# B4: automatic array growth - 12 requests with capacity 10 (needs growRequests)
inp="10\n"; for i in $(seq 1 12); do inp="${inp}1\nUser$i\n0300-1234567\nDept\n1\nIssue $i\nRoom $i\n0\n"; done; inp="${inp}2\n0\n"
run B4 "$inp"
expect B4 "12 request\(s\)\." "dynamic array grew beyond initial capacity"

# B5: staff capacity boundary: 3 jobs allowed, 4th refused
inp="10\n"; for i in 1 2 3 4; do inp="${inp}1\nUser$i\n0300-1234567\nDept\n3\nSecurity issue $i\nGate\n0\n"; done
for id in 1001 1002 1003 1004; do inp="${inp}10\n${id}\n1\n"; done; inp="${inp}0\n"
run B5 "$inp"
expect B5 "No available Security staff" "4th job refused when specialist is full"

# ---------------- ERROR CASES ----------------
# E1: invalid menu entries
run E1 "10\nabc\n99\n-1\n\n3.5\n0\n"
c=$(grep -c "Invalid input" "$RESULTS/E1.txt"); if [ "$c" -ge 5 ]; then echo "PASS  E1: 5 invalid menu entries rejected"; pass=$((pass+1)); else echo "FAIL  E1: invalid menu ($c)"; fail=$((fail+1)); fi

# E2: empty name, bad phone, then valid
run E2 "10\n1\n\nOmar\nabc\n12\n0300-1234567\nCS\n1\nTap\nR1\n0\n0\n"
expect E2 "This field cannot be empty" "empty name rejected"
expect E2 "Invalid phone" "bad phone rejected"
expect E2 "Request #1001 saved" "valid data then accepted"

# E3: unknown / closed IDs
run E3 "10\n5\n7777\n6\n7777\n10\n7777\n6\n1004\n0\n" sample
expect E3 "No request with ID 7777" "unknown ID reported"
expect E3 "Already closed" "closing a closed request refused"

# E4: corrupted + duplicate lines in data file are skipped, rest still loads
WORK_E4="$(mktemp -d)"; mkdir -p "$WORK_E4/data" "$WORK_E4/reports"
cp "$ROOT/data/staff.txt" "$WORK_E4/data/"
{ cat "$ROOT/data/requests.txt"; echo "garbage line"; echo "1001|Dup|0300-1234567|X|0|0|0|dup|loc|0|1|1|2026|0|0|0|1"; echo "2000|Bad|0300-1234567|X|9|0|0|bad category|loc|0|1|1|2026|0|0|0|1"; } > "$WORK_E4/data/requests.txt"
( cd "$WORK_E4" && printf "10\n0\n" | "$ROOT/$BIN" > "$RESULTS/E4.txt" 2>&1 )
expect E4 "3 invalid/duplicate request line" "3 bad lines skipped"
expect E4 "Loaded 6 request" "good records still loaded"

# E5: update rules
run E5 "10\n5\n1003\n1\n5\n1005\n3\n1\n0\n" sample
expect E5 "Assign staff first" "cannot start work on unassigned request"
expect E5 "Emergency requests must stay High or Critical" "emergency priority cannot be lowered"

# E6: emergency escalation at creation
run E6 "10\n1\nA\n0300-1234567\nD\n4\nSick\nR\n1\n0\n"
expect E6 "priority raised to High" "emergency filed as Low is escalated"

# E7: EOF in the middle of input still saves and exits cleanly
run E7 "10\n1\nOnly"
expect E7 "Input closed - saving data" "end-of-input handled safely"

echo; echo "Passed: $pass   Failed: $fail"
[ "$fail" -eq 0 ]

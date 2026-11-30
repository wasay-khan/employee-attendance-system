#!/usr/bin/env bash
# Scripted verification for the Employee Attendance System.
#
# Ye script program ko ek khaali scratch folder mein chala kar
# pehle se tayyar input "pipe" karti hai (jesay koi user type kar raha ho),
# phir output mein ummeed wali lines dhoondti hai.
# Istemaal:  bash tests/run_tests.sh     ya     make test

set -u
cd "$(dirname "$0")/.."
ROOT="$(pwd)"
BIN="$ROOT/attendance"

if [ ! -x "$BIN" ]; then
    echo "FAIL: '$BIN' nahi mila. Pehle 'make' chalao."
    exit 1
fi

TMP="$ROOT/tests/tmp_run"
rm -rf "$TMP"
mkdir -p "$TMP"
cd "$TMP"

PASS=0
FAIL=0
check() {
    # $1 = description, $2 = expected text, $3 = file to search
    if grep -qF "$2" "$3"; then
        echo "PASS: $1"
        PASS=$((PASS + 1))
    else
        echo "FAIL: $1  (expected: $2)"
        FAIL=$((FAIL + 1))
    fi
}

# ---------------------------------------------------------------
# Session 1: khaali data se shuru — add, duplicate, hazri, galtiyan,
# record, summary, search, list, remove
# ---------------------------------------------------------------
"$BIN" > session1.txt 2>&1 <<'INPUT'
1
101
Ali Raza
IT
Developer
1
102
Sara Khan
HR
Manager
1
101
Duplicate Dan
IT
Tester
4
101
2026-10-01
P
4
101
2026-10-02
A
4
101
2026-10-03
L
4
101
2026-02-30
P
4
999
2026-10-01
P
5
101
6
101
2026-10
3
2
ali
2
7
102
y
2
8
INPUT

check "Employee add hota hai"              "Employee added successfully."        session1.txt
check "Duplicate ID par saaf error"        "already exists"                      session1.txt
check "Hazri lagti hai (Present)"          "Attendance marked for 2026-10-01: Present" session1.txt
check "Galat date reject hoti hai (30 Feb)" "Invalid date"                       session1.txt
check "Na-maujood employee par error"      "No employee found with ID 999"       session1.txt
check "Record mein teeno status"           "2026-10-03  Leave"                   session1.txt
check "Summary: 1 Present"                 "Present: 1"                          session1.txt
check "Summary: 1 Absent"                  "Absent:  1"                          session1.txt
check "Summary: 1 Leave"                   "Leave:   1"                          session1.txt
check "Summary: percentage 33.33%"         "Attendance percentage: 33.33%"       session1.txt
check "Naam se search kaam karti hai"      "Ali Raza"                            session1.txt
check "Remove ho jata hai"                 "Employee removed."                   session1.txt
check "Remove ke baad sirf 1 employee"     "Total: 1 employee(s)"                session1.txt
check "Program saaf band hota hai"         "Data saved. Goodbye!"                session1.txt

# ---------------------------------------------------------------
# Session 2: persistence — program dobara kholo to data mojood ho
# ---------------------------------------------------------------
"$BIN" > session2.txt 2>&1 <<'INPUT'
2
5
101
8
INPUT

check "Dobara kholne par employee mojood"  "Ali Raza"                            session2.txt
check "Dobara kholne par hazri mojood"     "2026-10-01  Present"                 session2.txt

echo ""
echo "Natija: $PASS pass, $FAIL fail"
[ "$FAIL" -eq 0 ]

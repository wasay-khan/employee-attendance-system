# Employee Attendance System (C++)

A menu-driven console application to manage employees and their daily
attendance, written in modern **C++17** using only the standard library.
Data is stored in plain CSV files, so it persists between runs — no
database needed.

> This is a rebuild of a university course project (Programming
> Fundamentals + Software Engineering, University of Central Punjab),
> rewritten with a clean multi-file OOP structure.

## Features

- **Add employees** (ID, name, department, position) — duplicate IDs rejected
- **Mark attendance** per day: Present / Absent / Leave — re-marking the
  same day updates the existing record instead of duplicating it
- **View attendance record** of any employee, sorted by date
- **Monthly summary**: Present / Absent / Leave counts and attendance
  percentage for any month (`YYYY-MM`)
- **List all employees** and **search** by ID or by (partial) name,
  case-insensitive
- **Remove an employee** together with their attendance records
  (with a confirmation prompt)
- **Real date validation**: strict `YYYY-MM-DD` format plus calendar
  sanity — `2026-02-30` is rejected, leap years handled correctly
- **Crash-proof input**: typing letters where a number is expected just
  re-prompts; the program never hangs or crashes on bad input
- **CSV persistence**: every change is saved immediately to
  `data/employees.csv` and `data/attendance.csv`

## Project structure

```
week-01-project-02-employee-attendance-system/
├── include/                 ← header files (.h)
│   ├── Employee.h           ← one employee (ID, name, department, position)
│   ├── AttendanceRecord.h   ← one day's record + Status enum (Present/Absent/Leave)
│   ├── AttendanceSystem.h   ← the whole system: storage, search, summaries
│   └── Validation.h         ← date/month checking, string helpers
├── src/                     ← implementation files (.cpp)
│   ├── Employee.cpp
│   ├── AttendanceRecord.cpp
│   ├── AttendanceSystem.cpp
│   ├── Validation.cpp
│   └── main.cpp             ← menu loop and all user interaction
├── data/                    ← live data files (created automatically if missing)
│   ├── employees.csv
│   └── attendance.csv
├── sample_data/             ← starter data — copy into data/ to try it out
├── tests/
│   └── run_tests.sh         ← scripted end-to-end verification (16 checks)
├── Makefile
├── LEARNING_NOTES.md        ← full explanation in simple Roman Urdu
└── LICENSE                  ← MIT, © Abdul Wasay Khan
```

## Build & run

You need a C++17 compiler (`g++`).

```bash
# Build (no warnings with -Wall -Wextra)
make

# Run
./attendance
# — or —
make run
```

Without make:

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o attendance
./attendance
```

Run the program **from the project folder** — it reads and writes the
`data/` folder relative to where it is started.

To start from the sample data instead of an empty system:

```bash
cp sample_data/*.csv data/
```

## Sample session

Real output, using the sample data (3 employees already added):

```
Welcome to the Employee Attendance System!
Data is stored in the data/ folder (employees.csv, attendance.csv).

===== Employee Attendance System =====
1. Add Employee
2. List Employees
3. Search Employee
4. Mark Attendance
5. View Employee Attendance Record
6. Monthly Summary
7. Remove Employee
8. Exit
Choose an option (1-8): 4

--- Mark Attendance ---
Employee ID: 103
Date (YYYY-MM-DD): 2026-10-05
Status (P = Present, A = Absent, L = Leave): P
Attendance marked for 2026-10-05: Present

Choose an option (1-8): 6

--- Monthly Summary ---
Employee ID: 101
Month (YYYY-MM): 2026-10
Summary for Ali Raza in 2026-10:
  Present: 2
  Absent:  1
  Leave:   0
  Total marked days: 3
  Attendance percentage: 66.67%
```

## Testing

A scripted test session feeds the program prepared input (exactly like a
user typing), checks 16 behaviours — add, duplicate-ID error, marking,
invalid-date rejection (`2026-02-30`), monthly summary maths, search,
remove, and data persistence across a restart — and prints PASS/FAIL:

```bash
make test
# Natija: 16 pass, 0 fail
```

## Design notes

- **OOP & encapsulation** — each class owns its data as `private` members
  and exposes it through getters; the menu code never touches raw data.
- **`enum class Status`** — attendance can only ever be Present, Absent
  or Leave; typos like `"Presnt"` are impossible inside the program.
- **Separation of concerns** — `main.cpp` only talks to the user,
  `AttendanceSystem` holds all logic and storage, `Validation` holds all
  checking rules, mirroring how larger systems are layered.
- **Dates as `YYYY-MM-DD` strings** sort correctly with plain string
  comparison, and a month is just the first 7 characters — the strict
  validated format makes these simple tricks safe.

## License

MIT — © Abdul Wasay Khan. See [LICENSE](LICENSE).

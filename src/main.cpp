#include <iomanip>
#include <iostream>
#include <string>

#include "AttendanceSystem.h"
#include "Validation.h"

// ---------------------------------------------------------------
// Input helpers
//
// Saara input std::getline se lete hain aur numbers ko khud parse karte hain.
// Is se agar user number ki jagah lafz likh de, to program crash ya
// infinite loop mein nahi phansta (jo aam "cin >> int" wali galti hai).
// ---------------------------------------------------------------

static std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) return "";
    return validation::trim(line);
}

// Number parhna. User galat input de to dobara poochte hain — crash kabhi nahi.
// Input khatam ho jaye (EOF) to -1, taake program saaf tareeqay se band ho.
static int readInt(const std::string& prompt) {
    while (true) {
        std::string text = readLine(prompt);
        if (text.empty() && std::cin.eof()) return -1;
        try {
            std::size_t used = 0;
            int value = std::stoi(text, &used);
            if (used == text.size()) return value;  // poora text ek number tha
        } catch (const std::exception&) {
            // Neeche wala message kaafi hai.
        }
        std::cout << "  Please enter a valid whole number.\n";
        if (std::cin.eof()) return -1;
    }
}

static void printEmployeeRow(const Employee& e) {
    std::cout << "  ID " << e.getId() << " | " << e.getName() << " | "
              << e.getDepartment() << " | " << e.getPosition() << "\n";
}

// ---------------------------------------------------------------
// Menu actions
// ---------------------------------------------------------------

static void actionAddEmployee(AttendanceSystem& system) {
    std::cout << "\n--- Add Employee ---\n";
    int id = readInt("Employee ID: ");
    if (id == -1) return;
    std::string name = readLine("Name: ");
    std::string department = readLine("Department: ");
    std::string position = readLine("Position: ");

    std::string error;
    if (system.addEmployee(Employee(id, name, department, position), error)) {
        system.save();
        std::cout << "Employee added successfully.\n";
    } else {
        std::cout << "Error: " << error << "\n";
    }
}

static void actionListEmployees(const AttendanceSystem& system) {
    std::cout << "\n--- All Employees ---\n";
    if (system.employees().empty()) {
        std::cout << "  No employees yet. Add one first.\n";
        return;
    }
    for (const Employee& e : system.employees()) {
        printEmployeeRow(e);
    }
    std::cout << "  Total: " << system.employees().size() << " employee(s)\n";
}

static void actionSearch(AttendanceSystem& system) {
    std::cout << "\n--- Search Employee ---\n";
    std::string choice = readLine("Search by (1) ID or (2) Name: ");
    if (choice == "1") {
        int id = readInt("Enter ID: ");
        if (id == -1) return;
        const Employee* e = system.findById(id);
        if (e != nullptr) {
            printEmployeeRow(*e);
        } else {
            std::cout << "  No employee found with ID " << id << ".\n";
        }
    } else if (choice == "2") {
        std::string query = readLine("Enter name (or part of it): ");
        std::vector<Employee> matches = system.searchByName(query);
        if (matches.empty()) {
            std::cout << "  No employee name matches \"" << query << "\".\n";
        } else {
            for (const Employee& e : matches) printEmployeeRow(e);
        }
    } else {
        std::cout << "  Please choose 1 or 2.\n";
    }
}

static void actionMarkAttendance(AttendanceSystem& system) {
    std::cout << "\n--- Mark Attendance ---\n";
    int id = readInt("Employee ID: ");
    if (id == -1) return;
    std::string date = readLine("Date (YYYY-MM-DD): ");
    std::string statusText = readLine("Status (P = Present, A = Absent, L = Leave): ");

    Status status;
    if (!parseStatus(statusText, status)) {
        std::cout << "Error: Unknown status \"" << statusText
                  << "\". Use P, A or L.\n";
        return;
    }
    std::string error;
    bool updated = false;
    if (system.markAttendance(id, date, status, error, updated)) {
        system.save();
        std::cout << (updated ? "Attendance updated for " : "Attendance marked for ")
                  << date << ": " << statusToString(status) << "\n";
    } else {
        std::cout << "Error: " << error << "\n";
    }
}

static void actionViewRecord(AttendanceSystem& system) {
    std::cout << "\n--- Employee Attendance Record ---\n";
    int id = readInt("Employee ID: ");
    if (id == -1) return;
    const Employee* e = system.findById(id);
    if (e == nullptr) {
        std::cout << "  No employee found with ID " << id << ".\n";
        return;
    }
    std::cout << "Record for " << e->getName() << " (ID " << e->getId() << "):\n";
    std::vector<AttendanceRecord> records = system.recordsFor(id);
    if (records.empty()) {
        std::cout << "  No attendance records yet.\n";
        return;
    }
    for (const AttendanceRecord& r : records) {
        std::cout << "  " << r.getDate() << "  " << statusToString(r.getStatus()) << "\n";
    }
}

static void actionMonthlySummary(AttendanceSystem& system) {
    std::cout << "\n--- Monthly Summary ---\n";
    int id = readInt("Employee ID: ");
    if (id == -1) return;
    const Employee* e = system.findById(id);
    if (e == nullptr) {
        std::cout << "  No employee found with ID " << id << ".\n";
        return;
    }
    std::string month = readLine("Month (YYYY-MM): ");
    if (!validation::isValidMonth(month)) {
        std::cout << "Error: Invalid month. Use YYYY-MM format (e.g. 2026-10).\n";
        return;
    }
    AttendanceSystem::Summary s = system.monthlySummary(id, month);
    std::cout << "Summary for " << e->getName() << " in " << month << ":\n";
    std::cout << "  Present: " << s.present << "\n";
    std::cout << "  Absent:  " << s.absent << "\n";
    std::cout << "  Leave:   " << s.leave << "\n";
    std::cout << "  Total marked days: " << s.total() << "\n";
    std::cout << "  Attendance percentage: " << std::fixed << std::setprecision(2)
              << s.percentage() << "%\n";
}

static void actionRemoveEmployee(AttendanceSystem& system) {
    std::cout << "\n--- Remove Employee ---\n";
    int id = readInt("Employee ID to remove: ");
    if (id == -1) return;
    const Employee* e = system.findById(id);
    if (e == nullptr) {
        std::cout << "  No employee found with ID " << id << ".\n";
        return;
    }
    std::string confirm = readLine("Remove " + e->getName() +
                                   " and all their attendance records? (y/n): ");
    if (confirm != "y" && confirm != "Y") {
        std::cout << "  Cancelled.\n";
        return;
    }
    std::string error;
    if (system.removeEmployee(id, error)) {
        system.save();
        std::cout << "Employee removed.\n";
    } else {
        std::cout << "Error: " << error << "\n";
    }
}

static void printMenu() {
    std::cout << "\n===== Employee Attendance System =====\n"
              << "1. Add Employee\n"
              << "2. List Employees\n"
              << "3. Search Employee\n"
              << "4. Mark Attendance\n"
              << "5. View Employee Attendance Record\n"
              << "6. Monthly Summary\n"
              << "7. Remove Employee\n"
              << "8. Exit\n";
}

int main() {
    AttendanceSystem system("data");
    system.load();

    std::cout << "Welcome to the Employee Attendance System!\n";
    std::cout << "Data is stored in the data/ folder (employees.csv, attendance.csv).\n";

    bool running = true;
    while (running) {
        printMenu();
        int choice = readInt("Choose an option (1-8): ");
        switch (choice) {
            case 1: actionAddEmployee(system); break;
            case 2: actionListEmployees(system); break;
            case 3: actionSearch(system); break;
            case 4: actionMarkAttendance(system); break;
            case 5: actionViewRecord(system); break;
            case 6: actionMonthlySummary(system); break;
            case 7: actionRemoveEmployee(system); break;
            case 8:
            case -1:  // input khatam (EOF) — saaf band karo
                running = false;
                break;
            default:
                std::cout << "Invalid option. Please choose a number from 1 to 8.\n";
                break;
        }
    }

    system.save();
    std::cout << "Data saved. Goodbye!\n";
    return 0;
}

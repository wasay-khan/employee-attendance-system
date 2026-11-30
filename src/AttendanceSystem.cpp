#include "AttendanceSystem.h"

#include <algorithm>
#include <filesystem>
#include <fstream>

#include "Validation.h"

AttendanceSystem::AttendanceSystem(const std::string& dataDir)
    : employeesFile_(dataDir + "/employees.csv"),
      attendanceFile_(dataDir + "/attendance.csv") {}

void AttendanceSystem::load() {
    employees_.clear();
    records_.clear();

    std::ifstream empIn(employeesFile_);
    if (empIn) {
        std::string line;
        while (std::getline(empIn, line)) {
            line = validation::trim(line);
            if (line.empty()) continue;
            try {
                employees_.push_back(Employee::fromCSV(line));
            } catch (const std::exception&) {
                // Kharab line ko chup chaap skip kar do — ek galat line par
                // poora program band karna durust nahi.
                continue;
            }
        }
    }

    std::ifstream attIn(attendanceFile_);
    if (attIn) {
        std::string line;
        while (std::getline(attIn, line)) {
            line = validation::trim(line);
            if (line.empty()) continue;
            try {
                records_.push_back(AttendanceRecord::fromCSV(line));
            } catch (const std::exception&) {
                continue;
            }
        }
    }
}

void AttendanceSystem::save() const {
    // data/ folder na ho to khud bana lo (C++17 filesystem library).
    std::filesystem::path dir = std::filesystem::path(employeesFile_).parent_path();
    if (!dir.empty()) {
        std::error_code ec;
        std::filesystem::create_directories(dir, ec);
    }

    std::ofstream empOut(employeesFile_);
    if (empOut) {
        for (const Employee& e : employees_) {
            empOut << e.toCSV() << '\n';
        }
    }

    std::ofstream attOut(attendanceFile_);
    if (attOut) {
        for (const AttendanceRecord& r : records_) {
            attOut << r.toCSV() << '\n';
        }
    }
}

bool AttendanceSystem::addEmployee(const Employee& employee, std::string& error) {
    if (employee.getId() <= 0) {
        error = "Employee ID must be a positive number.";
        return false;
    }
    if (validation::trim(employee.getName()).empty()) {
        error = "Employee name cannot be empty.";
        return false;
    }
    if (!validation::isSafeCSVText(employee.getName()) ||
        !validation::isSafeCSVText(employee.getDepartment()) ||
        !validation::isSafeCSVText(employee.getPosition())) {
        error = "Name, department and position cannot contain commas.";
        return false;
    }
    if (findById(employee.getId()) != nullptr) {
        error = "An employee with ID " + std::to_string(employee.getId()) +
                " already exists.";
        return false;
    }
    employees_.push_back(employee);
    return true;
}

bool AttendanceSystem::removeEmployee(int employeeId, std::string& error) {
    auto it = std::find_if(employees_.begin(), employees_.end(),
                           [employeeId](const Employee& e) { return e.getId() == employeeId; });
    if (it == employees_.end()) {
        error = "No employee found with ID " + std::to_string(employeeId) + ".";
        return false;
    }
    employees_.erase(it);
    // Us employee ke purane attendance records bhi saath hata do,
    // warna "ghost" records reh jayenge jin ka malik hi nahi.
    records_.erase(std::remove_if(records_.begin(), records_.end(),
                                  [employeeId](const AttendanceRecord& r) {
                                      return r.getEmployeeId() == employeeId;
                                  }),
                   records_.end());
    return true;
}

const Employee* AttendanceSystem::findById(int employeeId) const {
    for (const Employee& e : employees_) {
        if (e.getId() == employeeId) return &e;
    }
    return nullptr;
}

std::vector<Employee> AttendanceSystem::searchByName(const std::string& query) const {
    const std::string needle = validation::toLower(validation::trim(query));
    std::vector<Employee> matches;
    if (needle.empty()) return matches;
    for (const Employee& e : employees_) {
        if (validation::toLower(e.getName()).find(needle) != std::string::npos) {
            matches.push_back(e);
        }
    }
    return matches;
}

const std::vector<Employee>& AttendanceSystem::employees() const {
    return employees_;
}

bool AttendanceSystem::markAttendance(int employeeId, const std::string& date,
                                      Status status, std::string& error, bool& updated) {
    updated = false;
    if (findById(employeeId) == nullptr) {
        error = "No employee found with ID " + std::to_string(employeeId) + ".";
        return false;
    }
    if (!validation::isValidDate(date)) {
        error = "Invalid date. Use a real date in YYYY-MM-DD format (e.g. 2026-10-05).";
        return false;
    }
    // Usi employee ki usi date ka record pehle se ho to naya banane ki
    // bajaye purana update kar do.
    for (AttendanceRecord& r : records_) {
        if (r.getEmployeeId() == employeeId && r.getDate() == date) {
            r.setStatus(status);
            updated = true;
            return true;
        }
    }
    records_.push_back(AttendanceRecord(employeeId, date, status));
    return true;
}

std::vector<AttendanceRecord> AttendanceSystem::recordsFor(int employeeId) const {
    std::vector<AttendanceRecord> result;
    for (const AttendanceRecord& r : records_) {
        if (r.getEmployeeId() == employeeId) result.push_back(r);
    }
    // "YYYY-MM-DD" strings ko aam tartib mein sort karna hi date ki tartib hai,
    // kyun ke format hamesha saal-mahina-din ki fixed shakal mein hota hai.
    std::sort(result.begin(), result.end(),
              [](const AttendanceRecord& a, const AttendanceRecord& b) {
                  return a.getDate() < b.getDate();
              });
    return result;
}

AttendanceSystem::Summary AttendanceSystem::monthlySummary(int employeeId,
                                                           const std::string& month) const {
    Summary summary;
    for (const AttendanceRecord& r : records_) {
        if (r.getEmployeeId() != employeeId) continue;
        // Date "2026-10-05" ka pehla hissa "2026-10" mahine se match karna.
        if (r.getDate().substr(0, 7) != month) continue;
        switch (r.getStatus()) {
            case Status::Present: ++summary.present; break;
            case Status::Absent:  ++summary.absent;  break;
            case Status::Leave:   ++summary.leave;   break;
        }
    }
    return summary;
}

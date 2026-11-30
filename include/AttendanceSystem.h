#ifndef ATTENDANCE_SYSTEM_H
#define ATTENDANCE_SYSTEM_H

#include <string>
#include <vector>

#include "AttendanceRecord.h"
#include "Employee.h"

// Poora system: saare employees aur unki hazri ke records ko sambhalta hai,
// aur CSV files mein save/load karta hai.
//
// Har changing function bool return karta hai: kaam ho jaye to true,
// na ho sakay to false aur "error" mein wajah (insani zubaan mein) milti hai,
// taake main.cpp user ko saaf message dikha sakay.
class AttendanceSystem {
public:
    // Ek mahine ki summary ka natija.
    struct Summary {
        int present = 0;
        int absent = 0;
        int leave = 0;

        int total() const { return present + absent + leave; }

        // Hazri ki percentage = Present / kul marked din * 100.
        // Koi record hi na ho to 0 (division by zero se bachav).
        double percentage() const {
            if (total() == 0) return 0.0;
            return (static_cast<double>(present) / total()) * 100.0;
        }
    };

    // dataDir wo folder hai jismein employees.csv aur attendance.csv rehti hain.
    explicit AttendanceSystem(const std::string& dataDir);

    // Files se data parhna. File na ho to system khaali shuru hota hai (koi error nahi).
    void load();
    // Maujooda data files mein likhna.
    void save() const;

    bool addEmployee(const Employee& employee, std::string& error);
    bool removeEmployee(int employeeId, std::string& error);

    // ID se employee dhoondna. Na mile to nullptr.
    const Employee* findById(int employeeId) const;

    // Naam ka hissa likhne se search (case-insensitive): "ali" se "Ali Raza" milega.
    std::vector<Employee> searchByName(const std::string& query) const;

    const std::vector<Employee>& employees() const;

    // Ek din ki hazri lagana. Usi din ka record pehle se ho to wo update ho jata hai
    // aur "updated" true ho jata hai (duplicate record nahi banta).
    bool markAttendance(int employeeId, const std::string& date, Status status,
                        std::string& error, bool& updated);

    // Ek employee ke saare records, date ke hisaab se tartib mein.
    std::vector<AttendanceRecord> recordsFor(int employeeId) const;

    // month "YYYY-MM" format mein, masalan "2026-10".
    Summary monthlySummary(int employeeId, const std::string& month) const;

private:
    std::string employeesFile_;
    std::string attendanceFile_;
    std::vector<Employee> employees_;
    std::vector<AttendanceRecord> records_;
};

#endif  // ATTENDANCE_SYSTEM_H

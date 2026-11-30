#include "AttendanceRecord.h"

#include <sstream>
#include <stdexcept>
#include <vector>

#include "Validation.h"

std::string statusToString(Status status) {
    switch (status) {
        case Status::Present: return "Present";
        case Status::Absent:  return "Absent";
        case Status::Leave:   return "Leave";
    }
    return "Unknown";  // Yahan kabhi nahi pohnchna chahiye; compiler ki warning se bachav.
}

bool parseStatus(const std::string& text, Status& out) {
    const std::string value = validation::toLower(validation::trim(text));
    if (value == "p" || value == "present") { out = Status::Present; return true; }
    if (value == "a" || value == "absent")  { out = Status::Absent;  return true; }
    if (value == "l" || value == "leave")   { out = Status::Leave;   return true; }
    return false;
}

AttendanceRecord::AttendanceRecord() : employeeId_(0), status_(Status::Present) {}

AttendanceRecord::AttendanceRecord(int employeeId, const std::string& date, Status status)
    : employeeId_(employeeId), date_(date), status_(status) {}

int AttendanceRecord::getEmployeeId() const { return employeeId_; }
const std::string& AttendanceRecord::getDate() const { return date_; }
Status AttendanceRecord::getStatus() const { return status_; }
void AttendanceRecord::setStatus(Status status) { status_ = status; }

std::string AttendanceRecord::toCSV() const {
    std::ostringstream out;
    out << employeeId_ << ',' << date_ << ',' << statusToString(status_);
    return out.str();
}

AttendanceRecord AttendanceRecord::fromCSV(const std::string& line) {
    std::vector<std::string> parts;
    std::stringstream ss(line);
    std::string part;
    while (std::getline(ss, part, ',')) {
        parts.push_back(part);
    }
    if (parts.size() != 3) {
        throw std::invalid_argument("Attendance CSV line must have 3 fields: " + line);
    }
    int employeeId = std::stoi(parts[0]);
    Status status;
    if (!parseStatus(parts[2], status)) {
        throw std::invalid_argument("Unknown attendance status in line: " + line);
    }
    return AttendanceRecord(employeeId, parts[1], status);
}

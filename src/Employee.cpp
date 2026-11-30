#include "Employee.h"

#include <sstream>
#include <stdexcept>
#include <vector>

Employee::Employee() : id_(0) {}

Employee::Employee(int id, const std::string& name,
                   const std::string& department, const std::string& position)
    : id_(id), name_(name), department_(department), position_(position) {}

int Employee::getId() const { return id_; }
const std::string& Employee::getName() const { return name_; }
const std::string& Employee::getDepartment() const { return department_; }
const std::string& Employee::getPosition() const { return position_; }

std::string Employee::toCSV() const {
    std::ostringstream out;
    out << id_ << ',' << name_ << ',' << department_ << ',' << position_;
    return out.str();
}

Employee Employee::fromCSV(const std::string& line) {
    // Line ko comma par toor kar 4 hisse banana.
    std::vector<std::string> parts;
    std::stringstream ss(line);
    std::string part;
    while (std::getline(ss, part, ',')) {
        parts.push_back(part);
    }
    if (parts.size() != 4) {
        throw std::invalid_argument("Employee CSV line must have 4 fields: " + line);
    }
    // std::stoi galat number par exception deta hai — caller (load) usay pakar leta hai.
    int id = std::stoi(parts[0]);
    return Employee(id, parts[1], parts[2], parts[3]);
}

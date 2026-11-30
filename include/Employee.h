#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include <string>

// Ek employee ki basic maloomat: ID, naam, department aur position.
// Data private hai (encapsulation) — bahar se sirf getters ke zariye milta hai.
class Employee {
public:
    Employee();
    Employee(int id, const std::string& name,
             const std::string& department, const std::string& position);

    int getId() const;
    const std::string& getName() const;
    const std::string& getDepartment() const;
    const std::string& getPosition() const;

    // CSV file mein save karne ke liye ek line banana: "101,Ali Raza,IT,Developer"
    std::string toCSV() const;

    // CSV ki ek line ko parh kar Employee object banana.
    // Line galat ho to std::invalid_argument exception throw hota hai.
    static Employee fromCSV(const std::string& line);

private:
    int id_;
    std::string name_;
    std::string department_;
    std::string position_;
};

#endif  // EMPLOYEE_H

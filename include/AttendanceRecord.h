#ifndef ATTENDANCE_RECORD_H
#define ATTENDANCE_RECORD_H

#include <string>

// Ek din ki hazri ki halat. enum class use karne se galat values
// (masalan "Presnt" jaisi typo) program mein aa hi nahi sakti.
enum class Status { Present, Absent, Leave };

// Status ko parhne ke qabil text mein badalna: Status::Present -> "Present"
std::string statusToString(Status status);

// User ke input ("P", "present", "LEAVE" waghera) ko Status mein badalna.
// Samajh na aaye to false return hota hai.
bool parseStatus(const std::string& text, Status& out);

// Ek employee ki ek din ki hazri ka record.
class AttendanceRecord {
public:
    AttendanceRecord();
    AttendanceRecord(int employeeId, const std::string& date, Status status);

    int getEmployeeId() const;
    const std::string& getDate() const;  // hamesha "YYYY-MM-DD" format mein
    Status getStatus() const;
    void setStatus(Status status);

    // CSV line: "101,2026-10-01,Present"
    std::string toCSV() const;
    static AttendanceRecord fromCSV(const std::string& line);

private:
    int employeeId_;
    std::string date_;
    Status status_;
};

#endif  // ATTENDANCE_RECORD_H

#include "Validation.h"

#include <algorithm>
#include <cctype>

namespace validation {

std::string trim(const std::string& text) {
    std::size_t start = 0;
    while (start < text.size() &&
           std::isspace(static_cast<unsigned char>(text[start]))) {
        ++start;
    }
    std::size_t end = text.size();
    while (end > start &&
           std::isspace(static_cast<unsigned char>(text[end - 1]))) {
        --end;
    }
    return text.substr(start, end - start);
}

std::string toLower(const std::string& text) {
    std::string result = text;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return result;
}

bool isLeapYear(int year) {
    // Leap year ka usool: 4 se taqseem ho, lekin 100 se honay par 400 se bhi hona chahiye.
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int daysInMonth(int year, int month) {
    static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month < 1 || month > 12) return 0;
    if (month == 2 && isLeapYear(year)) return 29;
    return days[month - 1];
}

namespace {
// "YYYY-MM-DD" ke hisso ko alag karna. Format theek na ho to false.
bool splitDate(const std::string& date, int& year, int& month, int& day) {
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') return false;
    for (std::size_t i = 0; i < date.size(); ++i) {
        if (i == 4 || i == 7) continue;
        if (!std::isdigit(static_cast<unsigned char>(date[i]))) return false;
    }
    year = std::stoi(date.substr(0, 4));
    month = std::stoi(date.substr(5, 2));
    day = std::stoi(date.substr(8, 2));
    return true;
}
}  // namespace

bool isValidDate(const std::string& date) {
    int year = 0, month = 0, day = 0;
    if (!splitDate(date, year, month, day)) return false;
    if (year < 1900 || year > 2100) return false;
    if (month < 1 || month > 12) return false;
    return day >= 1 && day <= daysInMonth(year, month);
}

bool isValidMonth(const std::string& month) {
    if (month.size() != 7 || month[4] != '-') return false;
    for (std::size_t i = 0; i < month.size(); ++i) {
        if (i == 4) continue;
        if (!std::isdigit(static_cast<unsigned char>(month[i]))) return false;
    }
    int year = std::stoi(month.substr(0, 4));
    int mon = std::stoi(month.substr(5, 2));
    return year >= 1900 && year <= 2100 && mon >= 1 && mon <= 12;
}

bool isSafeCSVText(const std::string& text) {
    return text.find(',') == std::string::npos &&
           text.find('\n') == std::string::npos &&
           text.find('\r') == std::string::npos;
}

}  // namespace validation

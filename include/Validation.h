#ifndef VALIDATION_H
#define VALIDATION_H

#include <string>

// Input ki jaanch (validation) ke chhote helper functions.
// Ye alag file mein hain taake har jagah dobara na likhne paren.

namespace validation {

// String ke shuru/aakhir ki extra spaces khatam karna.
std::string trim(const std::string& text);

// Saara text chhoti (lowercase) haroof mein badalna — search ke liye kaam aata hai.
std::string toLower(const std::string& text);

// Saal leap year hai ya nahi (29 February wala saal).
bool isLeapYear(int year);

// Kisi mahine mein kitne din hotay hain. Mahina 1-12 se bahar ho to 0.
int daysInMonth(int year, int month);

// Date bilkul "YYYY-MM-DD" format mein hai AUR asal calendar par mojood hai?
// Masalan "2026-02-30" format mein theek hai lekin asal date nahi — false hoga.
bool isValidDate(const std::string& date);

// Month "YYYY-MM" format mein hai aur mahina 01-12 ke andar hai?
bool isValidMonth(const std::string& month);

// CSV safety: text mein comma ya newline ho to CSV file kharab ho jati hai,
// is liye aisay naam/department allow nahi karte.
bool isSafeCSVText(const std::string& text);

}  // namespace validation

#endif  // VALIDATION_H

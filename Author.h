#ifndef AUTHOR_H
#define AUTHOR_H
#include <string>
#include <sstream>
#include <stdexcept>
class Author {
private:
    std::string name;
    int birthYear;
    static bool isValidYear(int year) { return year >= 1850 && year <= 2025; }
public:
    Author() : name("Unknown"), birthYear(1900) {}
    Author(const std::string& name, int birthYear) : name(name), birthYear(1900) { setBirthYear(birthYear); }
    const std::string& getName() const { return name; }
    int getBirthYear() const { return birthYear; }
    void setName(const std::string& n) { name = n; }
    void setBirthYear(int y) {
        if (!isValidYear(y)) throw std::invalid_argument("Invalid birthYear (1850–2025)");
        birthYear = y;
    }
    std::string to_string() const {
        std::ostringstream oss;
        oss << "Author{name='" << name << "', birthYear=" << birthYear << "}";
        return oss.str();
    }
};
#endif
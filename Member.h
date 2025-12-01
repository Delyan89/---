#ifndef MEMBER_H
#define MEMBER_H
#include <string>
#include <sstream>
#include <stdexcept>
class Member {
private:
    std::string name;
    std::string memberId;
    int yearJoined;
public:
    Member() : name("Unknown"), memberId("UNDEF"), yearJoined(2000) {}
    Member(const std::string& name,const std::string& memberId,int yearJoined)
        : name(name), memberId("UNDEF"), yearJoined(yearJoined) { setMemberId(memberId); }
    const std::string& getName() const { return name; }
    const std::string& getMemberId() const { return memberId; }
    int getYearJoined() const { return yearJoined; }
    void setName(const std::string& n) { name = n; }
    void setMemberId(const std::string& id) {
        if (id.empty()) throw std::invalid_argument("Empty memberId!");
        memberId = id;
    }
    void setYearJoined(int y) { yearJoined = y; }
    std::string to_string() const {
        std::ostringstream oss;
        oss << "Member{name='" << name << "', id='" << memberId << "', year=" << yearJoined << "}";
        return oss.str();
    }
};
#endif
#ifndef LOAN_H
#define LOAN_H
#include <string>
#include <sstream>
#include <stdexcept>
class Loan {
private:
    std::string isbn;
    std::string memberId;
    std::string startDate;
    std::string dueDate;
    bool returned;
public:
    Loan(const std::string& isbn,const std::string& memberId,const std::string& startDate,const std::string& dueDate,bool returned=false)
        : isbn(isbn), memberId(memberId), startDate(startDate), dueDate(dueDate), returned(returned) {
        if (isbn.empty() || memberId.empty()) throw std::invalid_argument("Loan fields empty!");
        if (dueDate < startDate) throw std::invalid_argument("dueDate must be >= startDate!");
    }
    const std::string& getIsbn() const { return isbn; }
    const std::string& getMemberId() const { return memberId; }
    const std::string& getStartDate() const { return startDate; }
    const std::string& getDueDate() const { return dueDate; }
    bool isReturned() const { return returned; }
    void markReturned() { returned = true; }
    bool isOverdue(const std::string& today) const { return !returned && dueDate < today; }
    std::string to_string() const {
        std::ostringstream oss;
        oss << "Loan{isbn='" << isbn << "', memberId='" << memberId
            << "', start=" << startDate << ", due=" << dueDate
            << ", returned=" << (returned ? "true" : "false") << "}";
        return oss.str();
    }
};
#endif
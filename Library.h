#ifndef LIBRARY_H
#define LIBRARY_H
#include "Book.h"
#include "Member.h"
#include "Loan.h"
#include <vector>
#include <sstream>
class Library {
private:
    std::vector<Book> books;
    std::vector<Member> members;
    std::vector<Loan> loans;
    const Member* findMember(const std::string& id) const {
        for (const auto& m : members)
            if (m.getMemberId() == id) return &m;
        return nullptr;
    }
public:
    void addBook(const Book& b) { books.push_back(b); }
    void addMember(const Member& m) { members.push_back(m); }
    bool hasBook(const std::string& isbn) const {
        for (const auto& b : books)
            if (b.getIsbn() == isbn) return true;
        return false;
    }
    bool isBookAvailable(const std::string& isbn) const {
        if (!hasBook(isbn)) return false;
        for (const auto& l : loans)
            if (l.getIsbn() == isbn && !l.isReturned()) return false;
        return true;
    }
    bool loanBook(const std::string& isbn,const std::string& memberId,const std::string& start,const std::string& due) {
        if (!hasBook(isbn)) return false;
        if (!findMember(memberId)) return false;
        if (!isBookAvailable(isbn)) return false;
        try { loans.emplace_back(isbn, memberId, start, due); }
        catch (...) { return false; }
        return true;
    }
    bool returnBook(const std::string& isbn,const std::string& memberId) {
        for (auto& l : loans)
            if (l.getIsbn() == isbn && l.getMemberId() == memberId && !l.isReturned()) {
                l.markReturned(); return true;
            }
        return false;
    }
    std::vector<Book> findByAuthor(const std::string& name) const {
        std::vector<Book> result;
        for (const auto& b : books)
            if (b.getAuthor().getName().find(name) != std::string::npos)
                result.push_back(b);
        return result;
    }
    std::string to_string() const {
        size_t active = 0;
        for (const auto& l : loans) if (!l.isReturned()) ++active;
        std::ostringstream oss;
        oss << "Library: books=" << books.size()
            << ", members=" << members.size()
            << ", active loans=" << active
            << ", total Book instances=" << Book::getTotalBooks();
        return oss.str();
    }
};
#endif
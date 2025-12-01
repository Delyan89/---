#ifndef BOOK_H
#define BOOK_H
#include "Author.h"
#include <string>
#include <sstream>
#include <stdexcept>
#include <utility>
class Book {
private:
    std::string title;
    Author author;
    int year;
    double price;
    std::string isbn;
    static int totalBooks;
    static bool isValidYear(int year) { return year >= 1400 && year <= 2100; }
    static bool isValidPrice(double price) { return price >= 0.0; }
public:
    Book() : title("Untitled"), author(), year(1900), price(0.0), isbn("UNKNOWN") { ++totalBooks; }
    Book(const std::string& title,const Author& author,int year,double price,const std::string& isbn)
        : title("Untitled"), author(author), year(1900), price(0.0), isbn("UNKNOWN") {
        setTitle(title); setYear(year); setPrice(price); setIsbn(isbn); ++totalBooks;
    }
    Book(const Book& other)
        : title(other.title), author(other.author), year(other.year), price(other.price), isbn(other.isbn) { ++totalBooks; }
    Book(Book&& other) noexcept
        : title(std::move(other.title)), author(std::move(other.author)), year(other.year), price(other.price), isbn(std::move(other.isbn)) { ++totalBooks; }
    Book& operator=(const Book& other) {
        if (this != &other) { title = other.title; author = other.author; year = other.year; price = other.price; isbn = other.isbn; }
        return *this;
    }
    Book& operator=(Book&& other) noexcept {
        if (this != &other) { title = std::move(other.title); author = std::move(other.author); year = other.year; price = other.price; isbn = std::move(other.isbn); }
        return *this;
    }
    ~Book() { --totalBooks; }
    const std::string& getTitle() const { return title; }
    const Author& getAuthor() const { return author; }
    int getYear() const { return year; }
    double getPrice() const { return price; }
    const std::string& getIsbn() const { return isbn; }
    void setTitle(const std::string& t) { title = t; }
    void setAuthor(const Author& a) { author = a; }
    void setYear(int y) { if (!isValidYear(y)) throw std::invalid_argument("Invalid book year!"); year = y; }
    void setPrice(double p) { if (!isValidPrice(p)) throw std::invalid_argument("Invalid price!"); price = p; }
    void setIsbn(const std::string& i) { if (i.empty()) throw std::invalid_argument("ISBN cannot be empty!"); isbn = i; }
    std::string to_string() const {
        std::ostringstream oss;
        oss << "Book{title='" << title << "', author='" << author.getName()
            << "', year=" << year << ", price=" << price << ", isbn='" << isbn << "'}";
        return oss.str();
    }
    static int getTotalBooks() { return totalBooks; }
};
inline int Book::totalBooks = 0;
#endif
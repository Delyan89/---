#include <iostream>
#include "Library.h"

int main() {
    Library lib;

    Author a{"George Orwell", 1903};
    Book b1{"1984", a, 1949, 19.99, "ISBN-ORW-1984"};
    Book b2{"Animal Farm", a, 1945, 14.50, "ISBN-ORW-AF"};

    lib.addBook(b1);
    lib.addBook(b2);

    lib.addMember(Member{"Maria Petrova", "M100", 2024});

    std::cout << lib.to_string() << "\n";

    if (lib.loanBook("ISBN-ORW-1984", "M100", "2025-10-01", "2025-10-15"))
        std::cout << "Loan created.\n";

    std::cout << "Available ISBN-ORW-1984? " << std::boolalpha
              << lib.isBookAvailable("ISBN-ORW-1984") << "\n";

    lib.returnBook("ISBN-ORW-1984", "M100");

    std::cout << "Available ISBN-ORW-1984? " << std::boolalpha
              << lib.isBookAvailable("ISBN-ORW-1984") << "\n";

    std::cout << "\nBooks by author containing 'Orwell':\n";
    for (const auto& bk : lib.findByAuthor("Orwell"))
        std::cout << bk.to_string() << "\n";

    return 0;
}
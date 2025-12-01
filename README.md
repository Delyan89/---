# Mini Library System (C++ | Header-only OOP Project)

Този проект представлява мини „Библиотечна система“, реализирана на C++,
която демонстрира основни принципи на обектно-ориентираното програмиране:

- капсулация
- const-коректност
- използване на конструктори и деструктори
- статични членове на клас
- валидация на данни
- Rule of 5
- работа с няколко взаимосвързани класа

Проектът е реализиран като **header-only** (всички класове са в `.h` файлове).

---

## :file_folder: Структура на проекта

library-system/
│
├── Author.h
├── Book.h
├── Member.h
├── Loan.h
├── Library.h
├── main.cpp
└── README.md

yaml
Copy code

---

## :gear: Компилиране и стартиране

Тъй като проектът е header-only, е необходимо да се компилира само `main.cpp`:

```bash
g++ -std=gnu++17 -Wall -Wextra -O2 -o library main.cpp
След това стартирай програмата с:

bash
Copy code
./library
Описание на класовете
Author
Клас, който представя автор.

Членове:

std::string name

int birthYear

Валидация:

годината на раждане се приема само в диапазон 1850 – 2025

Методи:

getters

setBirthYear(int)

std::string to_string() const

Book
Клас, който представя книга.

Членове:

std::string title

Author author

int year

double price

std::string isbn

Статичен член:

static int totalBooks — брои всички живи инстанции от тип Book.

Rule of 5:
Имплементирани са:

копиращ конструктор

преместващ конструктор

копиращ оператор =

преместващ оператор =

деструктор

Валидации:

year трябва да бъде в разумен диапазон

price >= 0

isbn не може да е празен

Методи:

getters

setters с валидация

std::string to_string() const

static int getTotalBooks()

Member
Клас, описващ читател.

Членове:

std::string name

std::string memberId

int yearJoined

Валидация:

memberId не може да бъде празен

Методи:

getters

setters

std::string to_string() const

Loan
Клас, който представя заем на книга.

Членове:

std::string isbn

std::string memberId

std::string startDate (формат YYYY-MM-DD)

std::string dueDate

bool returned

Валидация:

dueDate >= startDate (лексикографска проверка)

Методи:

markReturned()

bool isOverdue(const std::string& today) const

std::string to_string() const

Library
Клас, който съдържа всички данни в библиотеката.

Членове:

std::vector<Book> books

std::vector<Member> members

std::vector<Loan> loans

Методи:

void addBook(const Book&)

void addMember(const Member&)

bool hasBook(const std::string&) const

bool isBookAvailable(const std::string&) const

bool loanBook(const std::string&, const std::string&, const std::string&, const std::string&)

bool returnBook(const std::string&, const std::string&)

std::vector<Book> findByAuthor(const std::string&) const

std::string to_string() const

Примерен изход
Примерен изход от програмата (с George Orwell, 1984, Animal Farm):

text
Copy code
Library: books=2, members=1, active loans=0, total Book instances=2
Loan created.
Available ISBN-ORW-1984? false
Available ISBN-ORW-1984? true

Books by author containing 'Orwell':
Book{title='1984', author='George Orwell', year=1949, price=19.99, isbn='ISBN-ORW-1984'}
Book{title='Animal Farm', author='George Orwell', year=1945, price=14.5, isbn='ISBN-ORW-AF'}

--
```

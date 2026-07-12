#include "Library.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <iomanip>
#include <filesystem>

namespace fs = std::filesystem;

static std::string toLower(const std::string &s) {
    std::string r = s;
    std::transform(r.begin(), r.end(), r.begin(), ::tolower);
    return r;
}

Library::Library(const std::string &dataDir) : nextTransactionId(1) {
    fs::create_directories(dataDir);
    booksFile = dataDir + "/books.txt";
    usersFile = dataDir + "/users.txt";
    transactionsFile = dataDir + "/transactions.txt";
    loadAll();
}

Library::~Library() {
    // The 'users' vector holds base-class pointers (User*) to dynamically
    // allocated Student/Teacher objects. Because User declares a VIRTUAL
    // destructor, deleting through a base pointer correctly invokes the
    // derived class's destructor first -- no resource leaks.
    for (User *u : users) delete u;
    users.clear();
}

/* ============================== Book CRUD ============================== */

bool Library::bookExists(const std::string &isbn) const {
    for (const auto &b : books) if (b.getISBN() == isbn) return true;
    return false;
}

bool Library::addBook(const std::string &isbn, const std::string &title, const std::string &author,
                       const std::string &category, int totalCopies) {
    if (bookExists(isbn)) return false; // prevent duplicates
    books.emplace_back(isbn, title, author, category, totalCopies);
    saveBooks();
    return true;
}

bool Library::updateBook(const std::string &isbn, const std::string &title, const std::string &author,
                           const std::string &category, int totalCopies) {
    Book *b = findBookByISBN(isbn);
    if (!b) return false;
    b->setTitle(title);
    b->setAuthor(author);
    b->setCategory(category);
    b->setTotalCopies(totalCopies);
    saveBooks();
    return true;
}

bool Library::deleteBook(const std::string &isbn) {
    for (auto it = books.begin(); it != books.end(); ++it) {
        if (it->getISBN() == isbn) {
            // Refuse to delete a book that currently has copies on loan
            if (it->getAvailableCopies() < it->getTotalCopies()) return false;
            books.erase(it);
            saveBooks();
            return true;
        }
    }
    return false;
}

Book* Library::findBookByISBN(const std::string &isbn) {
    for (auto &b : books) if (b.getISBN() == isbn) return &b;
    return nullptr;
}

void Library::displayAllBooks() const {
    if (books.empty()) {
        std::cout << "No books in the library yet.\n";
        return;
    }
    std::cout << std::left
               << std::setw(16) << "ISBN" << " " << std::setw(28) << "Title" << " " << std::setw(20) << "Author"
               << " " << std::setw(22) << "Category" << " " << std::setw(7) << "Total" << " " << std::setw(9) << "Available" << "\n";
    std::cout << std::string(110, '-') << "\n";
    for (const auto &b : books) b.display();
}

/* ============================== Search (overloaded) ============================== */

std::vector<Book> Library::searchBooks(const std::string &keyword, char mode) const {
    std::vector<Book> result;
    std::string key = toLower(keyword);
    for (const auto &b : books) {
        std::string field;
        switch (mode) {
            case 't': field = toLower(b.getTitle()); break;
            case 'a': field = toLower(b.getAuthor()); break;
            case 'c': field = toLower(b.getCategory()); break;
            default: field = "";
        }
        if (field.find(key) != std::string::npos) result.push_back(b);
    }
    return result;
}

/* ============================== Member management ============================== */

bool Library::userExists(const std::string &userId) const {
    for (const auto *u : users) if (u->getUserId() == userId) return true;
    return false;
}

bool Library::registerStudent(const std::string &id, const std::string &name, const std::string &contact,
                               const std::string &email, const std::string &roll, const std::string &dept) {
    if (userExists(id)) return false;
    users.push_back(new Student(id, name, contact, email, roll, dept));
    saveUsers();
    return true;
}

bool Library::registerTeacher(const std::string &id, const std::string &name, const std::string &contact,
                               const std::string &email, const std::string &empId, const std::string &dept) {
    if (userExists(id)) return false;
    users.push_back(new Teacher(id, name, contact, email, empId, dept));
    saveUsers();
    return true;
}

bool Library::deleteMember(const std::string &userId) {
    if (countActiveLoansForUser(userId) > 0) return false; // cannot delete with active loans
    for (auto it = users.begin(); it != users.end(); ++it) {
        if ((*it)->getUserId() == userId) {
            delete *it;
            users.erase(it);
            saveUsers();
            return true;
        }
    }
    return false;
}

User* Library::findUserById(const std::string &userId) {
    for (auto *u : users) if (u->getUserId() == userId) return u;
    return nullptr;
}

void Library::displayAllMembers() const {
    if (users.empty()) {
        std::cout << "No members registered yet.\n";
        return;
    }
    std::cout << std::left
               << std::setw(10) << "User ID" << std::setw(20) << "Name" << std::setw(15) << "Contact"
               << std::setw(14) << "Type" << std::setw(12) << "Roll/EmpID" << std::setw(15) << "Department" << "\n";
    std::cout << std::string(86, '-') << "\n";
    // Runtime polymorphism: displayInfo() resolves to Student:: or Teacher::
    // automatically depending on the actual object each pointer refers to.
    for (const auto *u : users) u->displayInfo();
}

/* ============================== Issue / Return ============================== */

int Library::countActiveLoansForUser(const std::string &userId) const {
    int count = 0;
    for (const auto &t : transactions)
        if (t.getUserId() == userId && !t.isReturned()) count++;
    return count;
}

bool Library::issueBook(const std::string &isbn, const std::string &userId, std::string &errorMsg) {
    Book *book = findBookByISBN(isbn);
    if (!book) { errorMsg = "No book found with that ISBN."; return false; }

    User *user = findUserById(userId);
    if (!user) { errorMsg = "No member found with that User ID."; return false; }

    if (!book->isAvailable()) { errorMsg = "No copies of this book are currently available."; return false; }

    if (countActiveLoansForUser(userId) >= user->getMaxBooksAllowed()) {
        errorMsg = user->getUserType() + " has reached the maximum of " +
                   std::to_string(user->getMaxBooksAllowed()) + " borrowed books.";
        return false;
    }

    Date issue = Date::getCurrentDate();
    Date due = issue.addDays(LOAN_PERIOD_DAYS);

    Transaction t(nextTransactionId++, isbn, userId, issue, due);
    transactions.push_back(t);
    book->decreaseAvailable();

    saveBooks();
    saveTransactions();
    return true;
}

bool Library::returnBook(const std::string &isbn, const std::string &userId, double &fineCharged, std::string &errorMsg) {
    // Find the most recent un-returned transaction matching this book + user
    for (auto it = transactions.rbegin(); it != transactions.rend(); ++it) {
        if (it->getISBN() == isbn && it->getUserId() == userId && !it->isReturned()) {
            Date today = Date::getCurrentDate();
            int daysLate = today - it->getDueDate();
            if (daysLate < 0) daysLate = 0;

            User *user = findUserById(userId);
            double fine = (user && daysLate > 0) ? user->calculateFine(daysLate) : 0.0;
            // ^ Polymorphic call: Student vs Teacher charge different rates.

            it->markReturned(today, fine);
            fineCharged = fine;

            Book *book = findBookByISBN(isbn);
            if (book) book->increaseAvailable();

            saveBooks();
            saveTransactions();
            return true;
        }
    }
    errorMsg = "No matching active loan found for that ISBN and User ID.";
    return false;
}

void Library::displayActiveTransactions() const {
    bool any = false;
    std::cout << std::left
               << std::setw(6) << "ID" << " " << std::setw(16) << "ISBN" << " " << std::setw(10) << "UserID" << " "
               << std::setw(12) << "Issued" << " " << std::setw(12) << "Due" << " " << std::setw(12) << "Returned" << " "
               << std::setw(10) << "Status" << " " << "Fine\n";
    std::cout << std::string(100, '-') << "\n";
    for (const auto &t : transactions) {
        if (!t.isReturned()) { t.display(); any = true; }
    }
    if (!any) std::cout << "No books are currently issued.\n";
}

void Library::displayTransactionHistory() const {
    if (transactions.empty()) { std::cout << "No transactions recorded yet.\n"; return; }
    std::cout << std::left
               << std::setw(6) << "ID" << " " << std::setw(16) << "ISBN" << " " << std::setw(10) << "UserID" << " "
               << std::setw(12) << "Issued" << " " << std::setw(12) << "Due" << " " << std::setw(12) << "Returned" << " "
               << std::setw(10) << "Status" << " " << "Fine\n";
    std::cout << std::string(100, '-') << "\n";
    for (const auto &t : transactions) t.display();
}

void Library::displayOverdueReport() const {
    Date today = Date::getCurrentDate();
    bool any = false;
    std::cout << std::left
               << std::setw(6) << "ID" << " " << std::setw(16) << "ISBN" << " " << std::setw(10) << "UserID" << " "
               << std::setw(12) << "Due" << " " << std::setw(10) << "Days Late" << " " << "Projected Fine\n";
    std::cout << std::string(80, '-') << "\n";
    for (const auto &t : transactions) {
        if (!t.isReturned()) {
            int daysLate = today - t.getDueDate();
            if (daysLate > 0) {
                any = true;
                User *u = const_cast<Library*>(this)->findUserById(t.getUserId());
                double projectedFine = u ? u->calculateFine(daysLate) : 0.0;
                std::cout << std::left << std::setw(6) << t.getTransactionId() << " "
                          << std::setw(16) << t.getISBN() << " " << std::setw(10) << t.getUserId() << " "
                          << std::setw(12) << t.getDueDate().toString() << " " << std::setw(10) << daysLate << " "
                          << "Rs. " << std::fixed << std::setprecision(2) << projectedFine << "\n";
            }
        }
    }
    if (!any) std::cout << "No overdue books. Everything is on time!\n";
}

/* ============================== File persistence ============================== */

void Library::loadAll() {
    loadBooks();
    loadUsers();
    loadTransactions();
}

void Library::saveAll() const {
    saveBooks();
    saveUsers();
    saveTransactions();
}

void Library::loadBooks() {
    std::ifstream in(booksFile);
    if (!in.is_open()) return;
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        books.push_back(Book::fromFileString(line));
    }
}

void Library::saveBooks() const {
    std::ofstream out(booksFile, std::ios::trunc);
    for (const auto &b : books) out << b.toFileString() << "\n";
}

void Library::loadUsers() {
    std::ifstream in(usersFile);
    if (!in.is_open()) return;
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        if (line.rfind("STUDENT", 0) == 0) {
            users.push_back(new Student(Student::fromFileString(line)));
        } else if (line.rfind("TEACHER", 0) == 0) {
            users.push_back(new Teacher(Teacher::fromFileString(line)));
        }
    }
}

void Library::saveUsers() const {
    std::ofstream out(usersFile, std::ios::trunc);
    for (const auto *u : users) out << u->toFileString() << "\n"; // polymorphic toFileString()
}

void Library::loadTransactions() {
    std::ifstream in(transactionsFile);
    if (!in.is_open()) return;
    std::string line;
    int maxId = 0;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        Transaction t = Transaction::fromFileString(line);
        if (t.getTransactionId() > maxId) maxId = t.getTransactionId();
        transactions.push_back(t);
    }
    nextTransactionId = maxId + 1;
}

void Library::saveTransactions() const {
    std::ofstream out(transactionsFile, std::ios::trunc);
    for (const auto &t : transactions) out << t.toFileString() << "\n";
}

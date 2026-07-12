#ifndef LIBRARY_H
#define LIBRARY_H

#include <vector>
#include <string>
#include "Book.h"
#include "User.h"
#include "Transaction.h"

/*
 * Library Class
 * --------------
 * The central controller of the system. It OWNS collections of Book,
 * User (polymorphic: Student/Teacher) and Transaction objects, and is
 * responsible for all CRUD operations, issuing/returning books, search,
 * fine calculation, and persisting everything to text files.
 *
 * Demonstrates:
 *  - Object relationships / composition+aggregation: Library "has-a" list of
 *    Books, Users and Transactions.
 *  - Polymorphism in action: users vector holds User* (base class pointers)
 *    that actually point to Student or Teacher objects. Calling
 *    user->calculateFine(...) or user->displayInfo() automatically runs the
 *    correct derived-class version (runtime polymorphism).
 *  - Function overloading: multiple searchBooks() variants (compile-time
 *    polymorphism).
 *  - File handling: books.txt / users.txt / transactions.txt act as the
 *    system's simple flat-file "database".
 */
class Library {
private:
    std::vector<Book> books;
    std::vector<User*> users;              // polymorphic collection (Student*/Teacher*)
    std::vector<Transaction> transactions;
    int nextTransactionId;

    static const int LOAN_PERIOD_DAYS = 14; // standard borrowing period

    std::string booksFile;
    std::string usersFile;
    std::string transactionsFile;

public:
    Library(const std::string &dataDir = "data");
    ~Library(); // releases the User* pointers (no leaks)

    // ---------------- Book CRUD ----------------
    bool addBook(const std::string &isbn, const std::string &title, const std::string &author,
                 const std::string &category, int totalCopies);
    bool updateBook(const std::string &isbn, const std::string &title, const std::string &author,
                     const std::string &category, int totalCopies);
    bool deleteBook(const std::string &isbn);
    Book* findBookByISBN(const std::string &isbn);
    void displayAllBooks() const;
    bool bookExists(const std::string &isbn) const;

    // ---------------- Search (function overloading) ----------------
    std::vector<Book> searchBooks(const std::string &keyword, char mode) const;
    // mode: 't' = title, 'a' = author, 'c' = category

    // ---------------- Member management ----------------
    bool registerStudent(const std::string &id, const std::string &name, const std::string &contact,
                          const std::string &email, const std::string &roll, const std::string &dept);
    bool registerTeacher(const std::string &id, const std::string &name, const std::string &contact,
                          const std::string &email, const std::string &empId, const std::string &dept);
    bool deleteMember(const std::string &userId);
    User* findUserById(const std::string &userId);
    void displayAllMembers() const;
    bool userExists(const std::string &userId) const;

    // ---------------- Issue / Return ----------------
    int countActiveLoansForUser(const std::string &userId) const;
    bool issueBook(const std::string &isbn, const std::string &userId, std::string &errorMsg);
    bool returnBook(const std::string &isbn, const std::string &userId, double &fineCharged, std::string &errorMsg);
    void displayActiveTransactions() const;
    void displayTransactionHistory() const;
    void displayOverdueReport() const;

    // ---------------- File persistence ----------------
    void loadAll();
    void saveAll() const;

private:
    void loadBooks();
    void saveBooks() const;
    void loadUsers();
    void saveUsers() const;
    void loadTransactions();
    void saveTransactions() const;
};

#endif // LIBRARY_H

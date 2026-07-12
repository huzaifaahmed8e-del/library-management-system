#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
#include "Date.h"

/*
 * Transaction Class
 * ------------------
 * Represents a single issue/return event: which book, which user, when it
 * was issued, when it is due, when (if at all) it was returned, and any
 * fine incurred.
 *
 * Demonstrates:
 *  - Object relationships / composition: a Transaction "has-a" Date for each
 *    of issueDate, dueDate and returnDate, and references a Book and a User
 *    via their unique IDs (isbn / userId).
 *  - Encapsulation + constructor overloading.
 */
class Transaction {
private:
    int transactionId;
    std::string isbn;
    std::string userId;
    Date issueDate;
    Date dueDate;
    Date returnDate;
    bool returned;
    double fineAmount;

public:
    Transaction(); // default
    Transaction(int transactionId, const std::string &isbn, const std::string &userId,
                const Date &issueDate, const Date &dueDate); // parameterized

    int getTransactionId() const;
    std::string getISBN() const;
    std::string getUserId() const;
    Date getIssueDate() const;
    Date getDueDate() const;
    Date getReturnDate() const;
    bool isReturned() const;
    double getFineAmount() const;

    void markReturned(const Date &returnDate, double fine);

    void display() const;

    std::string toFileString() const;
    static Transaction fromFileString(const std::string &line);
};

#endif // TRANSACTION_H

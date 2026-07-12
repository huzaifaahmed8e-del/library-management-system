#include "Transaction.h"
#include <iostream>
#include <sstream>
#include <iomanip>

Transaction::Transaction()
    : transactionId(0), isbn(""), userId(""), issueDate(), dueDate(), returnDate(),
      returned(false), fineAmount(0.0) {}

Transaction::Transaction(int transactionId, const std::string &isbn, const std::string &userId,
                          const Date &issueDate, const Date &dueDate)
    : transactionId(transactionId), isbn(isbn), userId(userId), issueDate(issueDate),
      dueDate(dueDate), returnDate(), returned(false), fineAmount(0.0) {}

int Transaction::getTransactionId() const { return transactionId; }
std::string Transaction::getISBN() const { return isbn; }
std::string Transaction::getUserId() const { return userId; }
Date Transaction::getIssueDate() const { return issueDate; }
Date Transaction::getDueDate() const { return dueDate; }
Date Transaction::getReturnDate() const { return returnDate; }
bool Transaction::isReturned() const { return returned; }
double Transaction::getFineAmount() const { return fineAmount; }

void Transaction::markReturned(const Date &rDate, double fine) {
    returnDate = rDate;
    fineAmount = fine;
    returned = true;
}

void Transaction::display() const {
    std::cout << std::left
               << std::setw(6) << transactionId << " "
               << std::setw(16) << isbn << " "
               << std::setw(10) << userId << " "
               << std::setw(12) << issueDate.toString() << " "
               << std::setw(12) << dueDate.toString() << " "
               << std::setw(12) << (returned ? returnDate.toString() : std::string("-")) << " "
               << std::setw(10) << (returned ? "RETURNED" : "ISSUED") << " "
               << "Rs. " << std::fixed << std::setprecision(2) << fineAmount
               << "\n";
}

std::string Transaction::toFileString() const {
    std::ostringstream oss;
    oss << transactionId << "|" << isbn << "|" << userId << "|"
        << issueDate.toString() << "|" << dueDate.toString() << "|"
        << (returned ? returnDate.toString() : std::string("NA")) << "|"
        << (returned ? "1" : "0") << "|" << fineAmount;
    return oss.str();
}

Transaction Transaction::fromFileString(const std::string &line) {
    std::istringstream iss(line);
    std::string idStr, isbn, userId, issueStr, dueStr, retStr, returnedStr, fineStr;

    std::getline(iss, idStr, '|');
    std::getline(iss, isbn, '|');
    std::getline(iss, userId, '|');
    std::getline(iss, issueStr, '|');
    std::getline(iss, dueStr, '|');
    std::getline(iss, retStr, '|');
    std::getline(iss, returnedStr, '|');
    std::getline(iss, fineStr, '|');

    Transaction t(std::stoi(idStr), isbn, userId, Date::fromString(issueStr), Date::fromString(dueStr));
    if (returnedStr == "1") {
        t.markReturned(Date::fromString(retStr), fineStr.empty() ? 0.0 : std::stod(fineStr));
    }
    return t;
}

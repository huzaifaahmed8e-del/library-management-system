#include "Book.h"
#include <sstream>
#include <iostream>
#include <iomanip>

Book::Book() : isbn(""), title(""), author(""), category(""), totalCopies(0), availableCopies(0) {}

Book::Book(const std::string &isbn, const std::string &title, const std::string &author,
           const std::string &category, int totalCopies)
    : isbn(isbn), title(title), author(author), category(category),
      totalCopies(totalCopies), availableCopies(totalCopies) {}

std::string Book::getISBN() const { return isbn; }
std::string Book::getTitle() const { return title; }
std::string Book::getAuthor() const { return author; }
std::string Book::getCategory() const { return category; }
int Book::getTotalCopies() const { return totalCopies; }
int Book::getAvailableCopies() const { return availableCopies; }

void Book::setTitle(const std::string &t) { if (!t.empty()) title = t; }
void Book::setAuthor(const std::string &a) { if (!a.empty()) author = a; }
void Book::setCategory(const std::string &c) { if (!c.empty()) category = c; }

void Book::setTotalCopies(int t) {
    if (t < 0) return;
    int issuedCopies = totalCopies - availableCopies;
    totalCopies = t;
    availableCopies = (t - issuedCopies > 0) ? (t - issuedCopies) : 0;
}

bool Book::isAvailable() const { return availableCopies > 0; }

bool Book::decreaseAvailable() {
    if (availableCopies <= 0) return false;
    availableCopies--;
    return true;
}

void Book::increaseAvailable() {
    if (availableCopies < totalCopies) availableCopies++;
}

void Book::display() const {
    std::cout << std::left
               << std::setw(16) << isbn << " "
               << std::setw(28) << title << " "
               << std::setw(20) << author << " "
               << std::setw(22) << category << " "
               << std::setw(7) << totalCopies << " "
               << std::setw(9) << availableCopies
               << "\n";
}

std::string Book::toFileString() const {
    std::ostringstream oss;
    oss << isbn << "|" << title << "|" << author << "|" << category << "|"
        << totalCopies << "|" << availableCopies;
    return oss.str();
}

Book Book::fromFileString(const std::string &line) {
    std::istringstream iss(line);
    std::string isbn, title, author, category, totalStr, availStr;

    std::getline(iss, isbn, '|');
    std::getline(iss, title, '|');
    std::getline(iss, author, '|');
    std::getline(iss, category, '|');
    std::getline(iss, totalStr, '|');
    std::getline(iss, availStr, '|');

    Book b;
    b.isbn = isbn;
    b.title = title;
    b.author = author;
    b.category = category;
    b.totalCopies = totalStr.empty() ? 0 : std::stoi(totalStr);
    b.availableCopies = availStr.empty() ? 0 : std::stoi(availStr);
    return b;
}

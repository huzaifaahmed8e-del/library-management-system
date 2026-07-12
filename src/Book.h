#ifndef BOOK_H
#define BOOK_H

#include <string>

/*
 * Book Class
 * ----------
 * Represents a single book title held by the library (possibly with
 * multiple physical copies).
 *
 * Demonstrates:
 *  - Encapsulation: all data members are private; access is only through
 *    validated getters/setters.
 *  - Constructor overloading: default constructor + parameterized constructor.
 */
class Book {
private:
    std::string isbn;
    std::string title;
    std::string author;
    std::string category;
    int totalCopies;
    int availableCopies;

public:
    // Default constructor
    Book();

    // Parameterized constructor
    Book(const std::string &isbn, const std::string &title, const std::string &author,
         const std::string &category, int totalCopies);

    // ---- Getters ----
    std::string getISBN() const;
    std::string getTitle() const;
    std::string getAuthor() const;
    std::string getCategory() const;
    int getTotalCopies() const;
    int getAvailableCopies() const;

    // ---- Setters (validated) ----
    void setTitle(const std::string &t);
    void setAuthor(const std::string &a);
    void setCategory(const std::string &c);
    void setTotalCopies(int t); // also adjusts availableCopies proportionally

    // ---- Behaviour ----
    bool isAvailable() const;
    bool decreaseAvailable();   // called when a copy is issued; false if none available
    void increaseAvailable();   // called when a copy is returned

    void display() const;

    // ---- File persistence ----
    std::string toFileString() const;               // serialize -> "isbn|title|author|category|total|available"
    static Book fromFileString(const std::string &line); // deserialize
};

#endif // BOOK_H

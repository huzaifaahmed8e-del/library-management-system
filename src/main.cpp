/*
 * ============================================================================
 *  LIBRARY MANAGEMENT SYSTEM
 *  Air University - Department of Data Science
 *  OOP Project (C++)
 *
 *  Team:
 *    Syed Moiz Hasan  - 2540005
 *    Rahul            - 2540003
 *    Huzaifa Ahmed    - 2540009
 * ============================================================================
 *
 *  This file contains ONLY the user interface (menus + input validation).
 *  All business logic lives in the Library class and the Book, User and
 *  Transaction classes it manages -- see the other files in src/.
 */

#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include "Library.h"

using namespace std;

/* ---------------------------------------------------------------------- *
 *                         INPUT VALIDATION HELPERS
 * ---------------------------------------------------------------------- */

// Reads an integer within [minVal, maxVal], re-prompting on bad input.
int getIntInput(const string &prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal && value <= maxVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "  Invalid input. Please enter a number between " << minVal << " and " << maxVal << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Reads a positive integer (>= minVal), re-prompting on bad input.
int getPositiveInt(const string &prompt, int minVal = 1) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "  Invalid input. Please enter a whole number >= " << minVal << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Reads a non-empty line of text.
string getNonEmptyString(const string &prompt) {
    string value;
    while (true) {
        cout << prompt;
        getline(cin, value);
        // trim leading/trailing spaces
        size_t start = value.find_first_not_of(' ');
        size_t end = value.find_last_not_of(' ');
        if (start == string::npos) {
            cout << "  This field cannot be empty.\n";
            continue;
        }
        value = value.substr(start, end - start + 1);
        return value;
    }
}

// Reads an ISBN/ID-style token: non-empty, no '|' character (our file delimiter), no spaces.
string getTokenInput(const string &prompt) {
    string value;
    while (true) {
        cout << prompt;
        cin >> value;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (value.empty() || value.find('|') != string::npos) {
            cout << "  Invalid value. Try again.\n";
            continue;
        }
        return value;
    }
}

bool getYesNo(const string &prompt) {
    while (true) {
        cout << prompt << " (y/n): ";
        string v;
        getline(cin, v);
        if (!v.empty() && (v[0] == 'y' || v[0] == 'Y')) return true;
        if (!v.empty() && (v[0] == 'n' || v[0] == 'N')) return false;
        cout << "  Please answer y or n.\n";
    }
}

void pause() {
    cout << "\nPress ENTER to continue...";
    cin.get();
}

/* ---------------------------------------------------------------------- *
 *                              BOOK MANAGEMENT
 * ---------------------------------------------------------------------- */

void menuAddBook(Library &lib) {
    cout << "\n--- Add New Book ---\n";
    string isbn = getTokenInput("ISBN: ");
    if (lib.bookExists(isbn)) {
        cout << "  A book with this ISBN already exists.\n";
        return;
    }
    string title = getNonEmptyString("Title: ");
    string author = getNonEmptyString("Author: ");
    string category = getNonEmptyString("Category: ");
    int copies = getPositiveInt("Total Copies: ", 1);

    if (lib.addBook(isbn, title, author, category, copies))
        cout << "  Book added successfully.\n";
    else
        cout << "  Failed to add book (duplicate ISBN).\n";
}

void menuUpdateBook(Library &lib) {
    cout << "\n--- Update Book ---\n";
    string isbn = getTokenInput("Enter ISBN of book to update: ");
    Book *b = lib.findBookByISBN(isbn);
    if (!b) { cout << "  No book found with that ISBN.\n"; return; }

    cout << "  Current details -> ";
    b->display();

    string title = getNonEmptyString("New Title: ");
    string author = getNonEmptyString("New Author: ");
    string category = getNonEmptyString("New Category: ");
    int copies = getPositiveInt("New Total Copies: ", b->getTotalCopies() - b->getAvailableCopies());

    lib.updateBook(isbn, title, author, category, copies);
    cout << "  Book updated successfully.\n";
}

void menuDeleteBook(Library &lib) {
    cout << "\n--- Delete Book ---\n";
    string isbn = getTokenInput("Enter ISBN of book to delete: ");
    if (!lib.bookExists(isbn)) { cout << "  No book found with that ISBN.\n"; return; }
    if (!getYesNo("Are you sure you want to delete this book?")) { cout << "  Cancelled.\n"; return; }

    if (lib.deleteBook(isbn))
        cout << "  Book deleted successfully.\n";
    else
        cout << "  Cannot delete: some copies of this book are still on loan.\n";
}

void bookManagementMenu(Library &lib) {
    while (true) {
        cout << "\n===== BOOK MANAGEMENT =====\n"
             << "1. Add Book\n"
             << "2. Update Book\n"
             << "3. Delete Book\n"
             << "4. View All Books\n"
             << "5. Back to Main Menu\n";
        int choice = getIntInput("Choose an option: ", 1, 5);
        switch (choice) {
            case 1: menuAddBook(lib); break;
            case 2: menuUpdateBook(lib); break;
            case 3: menuDeleteBook(lib); break;
            case 4: cout << "\n--- All Books ---\n"; lib.displayAllBooks(); break;
            case 5: return;
        }
        if (choice != 5) pause();
    }
}

/* ---------------------------------------------------------------------- *
 *                            MEMBER MANAGEMENT
 * ---------------------------------------------------------------------- */

void menuRegisterStudent(Library &lib) {
    cout << "\n--- Register Student ---\n";
    string id = getTokenInput("User ID: ");
    if (lib.userExists(id)) { cout << "  A member with this User ID already exists.\n"; return; }
    string name = getNonEmptyString("Name: ");
    string contact = getNonEmptyString("Contact Number: ");
    string email = getNonEmptyString("Email: ");
    string roll = getTokenInput("Roll Number: ");
    string dept = getNonEmptyString("Department: ");

    if (lib.registerStudent(id, name, contact, email, roll, dept))
        cout << "  Student registered successfully (max 3 books at a time).\n";
    else
        cout << "  Registration failed (duplicate User ID).\n";
}

void menuRegisterTeacher(Library &lib) {
    cout << "\n--- Register Teacher ---\n";
    string id = getTokenInput("User ID: ");
    if (lib.userExists(id)) { cout << "  A member with this User ID already exists.\n"; return; }
    string name = getNonEmptyString("Name: ");
    string contact = getNonEmptyString("Contact Number: ");
    string email = getNonEmptyString("Email: ");
    string empId = getTokenInput("Employee ID: ");
    string dept = getNonEmptyString("Department: ");

    if (lib.registerTeacher(id, name, contact, email, empId, dept))
        cout << "  Teacher registered successfully (max 5 books at a time).\n";
    else
        cout << "  Registration failed (duplicate User ID).\n";
}

void menuDeleteMember(Library &lib) {
    cout << "\n--- Delete Member ---\n";
    string id = getTokenInput("Enter User ID to delete: ");
    if (!lib.userExists(id)) { cout << "  No member found with that User ID.\n"; return; }
    if (!getYesNo("Are you sure you want to delete this member?")) { cout << "  Cancelled.\n"; return; }

    if (lib.deleteMember(id))
        cout << "  Member deleted successfully.\n";
    else
        cout << "  Cannot delete: this member still has books on loan.\n";
}

void memberManagementMenu(Library &lib) {
    while (true) {
        cout << "\n===== MEMBER MANAGEMENT =====\n"
             << "1. Register Student\n"
             << "2. Register Teacher\n"
             << "3. Delete Member\n"
             << "4. View All Members\n"
             << "5. Back to Main Menu\n";
        int choice = getIntInput("Choose an option: ", 1, 5);
        switch (choice) {
            case 1: menuRegisterStudent(lib); break;
            case 2: menuRegisterTeacher(lib); break;
            case 3: menuDeleteMember(lib); break;
            case 4: cout << "\n--- All Members ---\n"; lib.displayAllMembers(); break;
            case 5: return;
        }
        if (choice != 5) pause();
    }
}

/* ---------------------------------------------------------------------- *
 *                            ISSUE / RETURN BOOKS
 * ---------------------------------------------------------------------- */

void menuIssueBook(Library &lib) {
    cout << "\n--- Issue Book ---\n";
    string isbn = getTokenInput("Book ISBN: ");
    string userId = getTokenInput("Member User ID: ");

    string err;
    if (lib.issueBook(isbn, userId, err))
        cout << "  Book issued successfully. Due in 14 days.\n";
    else
        cout << "  Could not issue book: " << err << "\n";
}

void menuReturnBook(Library &lib) {
    cout << "\n--- Return Book ---\n";
    string isbn = getTokenInput("Book ISBN: ");
    string userId = getTokenInput("Member User ID: ");

    double fine = 0.0;
    string err;
    if (lib.returnBook(isbn, userId, fine, err)) {
        cout << "  Book returned successfully.\n";
        if (fine > 0) cout << "  Late fine due: Rs. " << fixed << setprecision(2) << fine << "\n";
        else cout << "  Returned on time -- no fine.\n";
    } else {
        cout << "  Could not return book: " << err << "\n";
    }
}

void issueReturnMenu(Library &lib) {
    while (true) {
        cout << "\n===== ISSUE / RETURN BOOKS =====\n"
             << "1. Issue Book\n"
             << "2. Return Book\n"
             << "3. View Active Loans\n"
             << "4. View Full Transaction History\n"
             << "5. Back to Main Menu\n";
        int choice = getIntInput("Choose an option: ", 1, 5);
        switch (choice) {
            case 1: menuIssueBook(lib); break;
            case 2: menuReturnBook(lib); break;
            case 3: cout << "\n--- Active Loans ---\n"; lib.displayActiveTransactions(); break;
            case 4: cout << "\n--- Transaction History ---\n"; lib.displayTransactionHistory(); break;
            case 5: return;
        }
        if (choice != 5) pause();
    }
}

/* ---------------------------------------------------------------------- *
 *                                  SEARCH
 * ---------------------------------------------------------------------- */

void displaySearchResults(const vector<Book> &results) {
    if (results.empty()) { cout << "  No matching books found.\n"; return; }
    cout << left << setw(16) << "ISBN" << " " << setw(28) << "Title" << " " << setw(20) << "Author"
         << " " << setw(22) << "Category" << " " << setw(7) << "Total" << " " << setw(9) << "Available" << "\n";
    cout << string(110, '-') << "\n";
    for (const auto &b : results) b.display();
}

void searchMenu(Library &lib) {
    while (true) {
        cout << "\n===== SEARCH BOOKS =====\n"
             << "1. Search by Title\n"
             << "2. Search by Author\n"
             << "3. Search by Category\n"
             << "4. Back to Main Menu\n";
        int choice = getIntInput("Choose an option: ", 1, 4);
        if (choice == 4) return;

        string keyword = getNonEmptyString("Enter search keyword: ");
        char mode = (choice == 1) ? 't' : (choice == 2) ? 'a' : 'c';
        displaySearchResults(lib.searchBooks(keyword, mode));
        pause();
    }
}

/* ---------------------------------------------------------------------- *
 *                                 REPORTS
 * ---------------------------------------------------------------------- */

void reportsMenu(Library &lib) {
    while (true) {
        cout << "\n===== REPORTS =====\n"
             << "1. Overdue Books Report\n"
             << "2. Back to Main Menu\n";
        int choice = getIntInput("Choose an option: ", 1, 2);
        if (choice == 2) return;
        cout << "\n--- Overdue Books ---\n";
        lib.displayOverdueReport();
        pause();
    }
}

/* ---------------------------------------------------------------------- *
 *                                MAIN MENU
 * ---------------------------------------------------------------------- */

int main() {
    Library lib; // automatically loads books.txt / users.txt / transactions.txt

    cout << "============================================\n";
    cout << "   LIBRARY MANAGEMENT SYSTEM\n";
    cout << "   Air University - BS Data Science\n";
    cout << "============================================\n";

    while (true) {
        cout << "\n================ MAIN MENU ================\n"
             << "1. Book Management\n"
             << "2. Member Management\n"
             << "3. Issue / Return Books\n"
             << "4. Search Books\n"
             << "5. Reports\n"
             << "6. Exit\n";
        int choice = getIntInput("Choose an option: ", 1, 6);

        switch (choice) {
            case 1: bookManagementMenu(lib); break;
            case 2: memberManagementMenu(lib); break;
            case 3: issueReturnMenu(lib); break;
            case 4: searchMenu(lib); break;
            case 5: reportsMenu(lib); break;
            case 6:
                lib.saveAll();
                cout << "\nAll data saved. Goodbye!\n";
                return 0;
        }
    }
}

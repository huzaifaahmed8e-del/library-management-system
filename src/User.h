#ifndef USER_H
#define USER_H

#include <string>

/*
 * User Class Hierarchy
 * ---------------------
 * User is an ABSTRACT base class (it has pure virtual functions and cannot
 * be instantiated directly). Student and Teacher INHERIT from User and
 * provide their own implementation of the virtual functions.
 *
 * Demonstrates:
 *  - Inheritance: Student and Teacher derive from User.
 *  - Encapsulation: protected/private members reached only via accessors.
 *  - Polymorphism (runtime): getUserType(), calculateFine() and displayInfo()
 *    are declared 'virtual' in User and overridden in the derived classes.
 *    When called through a base-class pointer (User*), the correct derived
 *    version automatically runs.
 *  - Constructors: default + parameterized constructors in every class.
 */
class User {
protected:
    std::string userId;
    std::string name;
    std::string contact;
    std::string email;
    int maxBooksAllowed;

public:
    User();
    User(const std::string &userId, const std::string &name,
         const std::string &contact, const std::string &email, int maxBooksAllowed);

    virtual ~User(); // virtual destructor: required for safe polymorphic deletion

    // ---- Getters ----
    std::string getUserId() const;
    std::string getName() const;
    std::string getContact() const;
    std::string getEmail() const;
    int getMaxBooksAllowed() const;

    // ---- Setters ----
    void setContact(const std::string &c);
    void setEmail(const std::string &e);
    void setName(const std::string &n);

    // ---- Pure virtual functions: every derived class MUST implement these ----
    virtual std::string getUserType() const = 0;
    virtual double calculateFine(int daysLate) const = 0;
    virtual std::string toFileString() const = 0;

    // ---- Virtual function with a base implementation, can still be overridden ----
    virtual void displayInfo() const;
};

/* ---------------------------------------------------------------------- */

class Student : public User {
private:
    std::string rollNumber;
    std::string department;

public:
    Student();
    Student(const std::string &userId, const std::string &name, const std::string &contact,
            const std::string &email, const std::string &rollNumber, const std::string &department);

    std::string getRollNumber() const;
    std::string getDepartment() const;

    // ---- Overridden virtual functions ----
    std::string getUserType() const override;
    double calculateFine(int daysLate) const override; // Rs. 10 / day
    void displayInfo() const override;
    std::string toFileString() const override;

    static Student fromFileString(const std::string &line);
};

/* ---------------------------------------------------------------------- */

class Teacher : public User {
private:
    std::string employeeId;
    std::string department;

public:
    Teacher();
    Teacher(const std::string &userId, const std::string &name, const std::string &contact,
            const std::string &email, const std::string &employeeId, const std::string &department);

    std::string getEmployeeId() const;
    std::string getDepartment() const;

    // ---- Overridden virtual functions ----
    std::string getUserType() const override;
    double calculateFine(int daysLate) const override; // Rs. 5 / day (staff discount)
    void displayInfo() const override;
    std::string toFileString() const override;

    static Teacher fromFileString(const std::string &line);
};

#endif // USER_H

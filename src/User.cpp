#include "User.h"
#include <iostream>
#include <sstream>
#include <iomanip>

/* ===================== User (abstract base) ===================== */

User::User() : userId(""), name(""), contact(""), email(""), maxBooksAllowed(0) {}

User::User(const std::string &userId, const std::string &name, const std::string &contact,
           const std::string &email, int maxBooksAllowed)
    : userId(userId), name(name), contact(contact), email(email), maxBooksAllowed(maxBooksAllowed) {}

User::~User() {}

std::string User::getUserId() const { return userId; }
std::string User::getName() const { return name; }
std::string User::getContact() const { return contact; }
std::string User::getEmail() const { return email; }
int User::getMaxBooksAllowed() const { return maxBooksAllowed; }

void User::setContact(const std::string &c) { if (!c.empty()) contact = c; }
void User::setEmail(const std::string &e) { if (!e.empty()) email = e; }
void User::setName(const std::string &n) { if (!n.empty()) name = n; }

void User::displayInfo() const {
    std::cout << std::left << std::setw(10) << userId << std::setw(20) << name
               << std::setw(15) << contact << std::setw(14) << getUserType();
}

/* ============================= Student ============================= */

Student::Student() : User(), rollNumber(""), department("") {}

Student::Student(const std::string &userId, const std::string &name, const std::string &contact,
                  const std::string &email, const std::string &rollNumber, const std::string &department)
    : User(userId, name, contact, email, 3), // Students may borrow up to 3 books
      rollNumber(rollNumber), department(department) {}

std::string Student::getRollNumber() const { return rollNumber; }
std::string Student::getDepartment() const { return department; }

std::string Student::getUserType() const { return "Student"; }

double Student::calculateFine(int daysLate) const {
    if (daysLate <= 0) return 0.0;
    const double RATE_PER_DAY = 10.0; // Rs. 10/day for students
    return daysLate * RATE_PER_DAY;
}

void Student::displayInfo() const {
    User::displayInfo();
    std::cout << std::left << std::setw(12) << rollNumber << std::setw(15) << department << "\n";
}

std::string Student::toFileString() const {
    std::ostringstream oss;
    oss << "STUDENT|" << userId << "|" << name << "|" << contact << "|" << email << "|"
        << rollNumber << "|" << department;
    return oss.str();
}

Student Student::fromFileString(const std::string &line) {
    std::istringstream iss(line);
    std::string tag, id, name, contact, email, roll, dept;
    std::getline(iss, tag, '|');
    std::getline(iss, id, '|');
    std::getline(iss, name, '|');
    std::getline(iss, contact, '|');
    std::getline(iss, email, '|');
    std::getline(iss, roll, '|');
    std::getline(iss, dept, '|');
    return Student(id, name, contact, email, roll, dept);
}

/* ============================= Teacher ============================= */

Teacher::Teacher() : User(), employeeId(""), department("") {}

Teacher::Teacher(const std::string &userId, const std::string &name, const std::string &contact,
                  const std::string &email, const std::string &employeeId, const std::string &department)
    : User(userId, name, contact, email, 5), // Teachers may borrow up to 5 books
      employeeId(employeeId), department(department) {}

std::string Teacher::getEmployeeId() const { return employeeId; }
std::string Teacher::getDepartment() const { return department; }

std::string Teacher::getUserType() const { return "Teacher"; }

double Teacher::calculateFine(int daysLate) const {
    if (daysLate <= 0) return 0.0;
    const double RATE_PER_DAY = 5.0; // Rs. 5/day -- staff discount
    return daysLate * RATE_PER_DAY;
}

void Teacher::displayInfo() const {
    User::displayInfo();
    std::cout << std::left << std::setw(12) << employeeId << std::setw(15) << department << "\n";
}

std::string Teacher::toFileString() const {
    std::ostringstream oss;
    oss << "TEACHER|" << userId << "|" << name << "|" << contact << "|" << email << "|"
        << employeeId << "|" << department;
    return oss.str();
}

Teacher Teacher::fromFileString(const std::string &line) {
    std::istringstream iss(line);
    std::string tag, id, name, contact, email, empId, dept;
    std::getline(iss, tag, '|');
    std::getline(iss, id, '|');
    std::getline(iss, name, '|');
    std::getline(iss, contact, '|');
    std::getline(iss, email, '|');
    std::getline(iss, empId, '|');
    std::getline(iss, dept, '|');
    return Teacher(id, name, contact, email, empId, dept);
}

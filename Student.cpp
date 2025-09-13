#include "Student.hpp"
#include <iostream>

using namespace std;

Student::Student(const string &name, const string &id) : User(name, id) {}

int Student::getMaxBooks() const {
    return 3;
}

int Student::getBorrowedDays() const {
    return 14;
}

void Student::printInfo() {
    User::printInfo();
    std::cout << "Type: Student\n";
}

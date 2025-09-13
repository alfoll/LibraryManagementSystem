#include "Faculty.hpp"
#include <iostream>

using namespace std;

Faculty::Faculty(const string &name, const string &id) : User(name, id) {}

int Faculty::getMaxBooks() const {
    return 10;
}

int Faculty::getBorrowedDays() const {
    return 30;
}

void Faculty::printInfo() {
    User::printInfo();
    std::cout << "Type: Faculty\n";
}
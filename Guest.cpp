#include "Guest.hpp"
#include <iostream>

using namespace std;

Guest::Guest(const string &name, const string &id) : User(name, id) {}

int Guest::getMaxBooks() const {
    return 1;
}

int Guest::getBorrowedDays() const {
    return 7;
}

void Guest::printInfo() {
    User::printInfo();
    std::cout << "Type: Guest\n";
}
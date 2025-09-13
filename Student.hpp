#pragma once

#include "User.hpp"

using namespace std;

class Student : public User {
public:
    Student(const string& name, const string& id);

    // методы
    int getMaxBooks() const override;
    int getBorrowedDays() const override;

    void printInfo() override;
};
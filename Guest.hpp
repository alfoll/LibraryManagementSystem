#pragma once

#include "User.hpp"

using namespace std;

class Guest : public User {
public:
    Guest(const string& name, const string& id);

    // методы
    int getMaxBooks() const override;
    int getBorrowedDays() const override;

    void printInfo() override;
};
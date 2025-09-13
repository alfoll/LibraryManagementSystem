#pragma once

#include "User.hpp"

using namespace std;

class Faculty : public User {
public:
    Faculty(const string& name, const string& id);

    // методы
    int getMaxBooks() const override;
    int getBorrowedDays() const override;

    void printInfo() override;
};
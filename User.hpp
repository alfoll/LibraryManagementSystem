#pragma once


#include <string>
#include <vector>

using namespace std;

class User {
private:
    string name;
    string id;
    vector<string> borrowedBooks;

public:
    // конструктор
    User(const string& name, const string& id);

    // виртуальный деструктор
    virtual ~User() = default;

    // геттеры
    string getName() const;
    string getId() const;
    const vector<string>& getBorrowedBooks() const;
    int getNumOfBorrowedBooks() const;

    // виртуальные методы
    virtual int getMaxBooks() const = 0;
    virtual int getBorrowedDays() const = 0;

    // общие методы
    bool canBorrow() const;
    bool hasBook(const string& isbn) const;
    void borrowBook(const string& isbn);
    void returnBook(const string& isbn);

    virtual void printInfo();
};
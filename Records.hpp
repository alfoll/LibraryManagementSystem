#pragma once

#include <string>
#include <chrono>
#include <stdexcept>

using namespace std;

class BorrowRecord {
private:
    string isbn;
    string userID;
    chrono::year_month_day borrowDate;
    chrono::year_month_day dueDate;
    bool returned;

public:
    // конструктор
    BorrowRecord(const string& isbn, const string& userID, const string& userType);

    // геттеры
    string getISBN() const;
    string getUserID() const;
    const std::chrono::year_month_day& getBorrowDate() const;
    const std::chrono::year_month_day& getDueDate() const;
    bool getReterned() const;

    int getRemainingDays() const;
    bool isOverdue() const;

    void markReturned();

    void printRecords() const;
};
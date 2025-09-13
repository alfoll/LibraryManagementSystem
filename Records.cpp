#include "Records.hpp"
#include <iostream>

#include "Book.hpp"

BorrowRecord::BorrowRecord(const string &isbn, const string &userID, const string &userType) : isbn(isbn), userID(userID), returned(false) {
    int borrowDays;

    if (userType == "Student")
        borrowDays = 14;
    else if (userType == "Faculty")
        borrowDays = 30;
    else if (userType == "Guest")
        borrowDays = 7;
    else
        throw std::invalid_argument("Invalid user");


    auto today = std::chrono::floor<std::chrono::days>(std::chrono::system_clock::now());
    borrowDate = std::chrono::year_month_day{today};
    dueDate = std::chrono::year_month_day{today + std::chrono::days(borrowDays)};
}

string BorrowRecord::getISBN() const {
    return isbn;
}

string BorrowRecord::getUserID() const {
    return userID;
}

const std::chrono::year_month_day &BorrowRecord::getBorrowDate() const {
    return borrowDate;
}

const std::chrono::year_month_day &BorrowRecord::getDueDate() const {
    return dueDate;
}

bool BorrowRecord::getReterned() const {
    return returned;
}

int BorrowRecord::getRemainingDays() const {
    auto today = std::chrono::floor<std::chrono::days>(std::chrono::system_clock::now());
    auto days = std::chrono::sys_days(dueDate);
    auto difference = days - today;
    return std::max<int>(difference.count(), 0);
}

bool BorrowRecord::isOverdue() const {
    return getRemainingDays() <= 0 && !getReterned();
}

void BorrowRecord::markReturned() {
    returned = true;
}

void BorrowRecord::printRecords() const {
    std::cout << "Borrowed: " << getBorrowDate() << "\n";
    cout << "Due: " << getDueDate() << "\n";
    cout << "Status: " << (getReterned() ? "RETURNED" : "BORROWED");

    if (!getReterned() && isOverdue()) {
        cout << " [OVERDUE!]";
        cout << " Days overdue: " << -getRemainingDays();
    }
    cout << "\n-----------------\n";
}

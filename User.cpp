#include "User.hpp"
#include <iostream>
#include <algorithm>
#include <stdexcept>


using namespace std;

User::User(const string &name, const string &id) : name(name), id(id) {
    if (name.empty() || id.empty()) {
        throw invalid_argument("Name, ID and email cannot be empty\n");
    }
}

string User::getName() const {
    return name;
}

string User::getId() const {
    return id;
}

const vector<string> &User::getBorrowedBooks() const {
    return borrowedBooks;
}

int User::getNumOfBorrowedBooks() const {
    return borrowedBooks.size();
}


bool User::canBorrow() const {
    return (borrowedBooks.size() < getMaxBooks());
}

bool User::hasBook(const string &isbn) const {
    return find(borrowedBooks.begin(), borrowedBooks.end(), isbn) != borrowedBooks.end(); 
}

void User::borrowBook(const string &isbn) {
    if (hasBook(isbn)) {
        cout << "There is already such a book.\n";
        return;
        // throw std::runtime_error("There is already such a book.");
    }

    borrowedBooks.push_back(isbn);
}

void User::returnBook(const string &isbn) {
    if (!hasBook(isbn)) {
        cout << "Error. There is no such book.\n";
        // throw std::runtime_error("There is no such book.");
        return;
    }

    auto it = std::find(borrowedBooks.begin(), borrowedBooks.end(), isbn);
    borrowedBooks.erase(it);
}

void User::printInfo() {
    std::cout << "Name: " << getName() << "\nID: " << getId()
            << "\nNumber of borrowed books: " << getNumOfBorrowedBooks() << "/" << getMaxBooks()
            << "\nBorrowed books: " << "\n";

    if (borrowedBooks.empty()) {
        cout << "There are no borrowed books.\n";
    }
    else {
        for (const auto& isbn : borrowedBooks) {
            std::cout << isbn << " ";
        }
        std::cout << "\n";
    }
}

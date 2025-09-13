#include "Library.hpp"
#include <iostream>
#include <algorithm>
#include <stdexcept>

using namespace std;

void Library::addBook(const string &title, const string &author, const string &isbn) {
    if (books.find(isbn) != books.end()) {
        cout << "There is already such book.\n";
        // throw std::runtime_error("There is already such book.\n");
    }
    books.emplace(isbn, Book(title, author, isbn));
}

void Library::removeBook(const string &isbn) {
    auto it = books.find(isbn);
    if (!it->second.getIsAvailable()) {
        cout << "There is no such book.\n";
        return;
        // throw std::runtime_error("There is no such book.\n");
    }
    books.erase(it);
}

Book *Library::findBook(const string &isbn) {
    auto it = books.find(isbn);
    if (it != books.end()) return &it->second;
    return nullptr;
}

std::vector<Book *> Library::searchBooks(const std::string &query) {
    std::vector<Book*> res;

    for (auto& pair : books) {
        Book& book = pair.second;

        if (book.getTitle().find(query) != std::string::npos ||
            book.getAuthor().find(query) != std::string::npos ||
            book.getISBN().find(query) != std::string::npos) {
            res.push_back(&book);
        }
    return res;
    }
}

void Library::registerUser(const string &name, const string &id, const string &userType) {
    if (users.find(id) != users.end()) {
        cout << "There is already such user.\n";
        return;
        // throw std::runtime_error("There is already such user.\n");
    }
    if (userType == "Student") users[id] = std::make_unique<Student>(name, id);
    else if (userType == "Faculty") users[id] = std::make_unique<Faculty>(name, id);
    else if (userType == "Guest") users[id] = std::make_unique<Guest>(name, id);
    else throw std::invalid_argument("Invalid user");
}

User *Library::findUser(const string &userId) {
    auto it = users.find(userId);
    if (it != users.end()) return it->second.get();
    return nullptr;
}

void Library::borrowBook(const string &userId, const string &isbn, const string& userType) {
    User* user = findUser(userId);
    Book* book = findBook(isbn);

    if (!user || !book) {
        cout << "There is no such user or book.\n";
        return;
        // throw std::runtime_error("There is no such user or book.\n");
    }
    if (!book->getIsAvailable()) {
        cout << "This book is not available now.\n";
        return;
        // throw std::runtime_error("This book is not available now.\n");
    }
    if (user->hasBook(isbn)) {
        cout << "This user is already has this book.\n";
        return;
        // throw std::runtime_error("This user is already has this book.\n");
    }
    if (!user->canBorrow()) {
        cout << "This user can not borrow this book.\n";
        return;
        // throw std::runtime_error("This user can not borrow this book.\n");
    }

    user->borrowBook(isbn);
    book->setIsAvailable(false);

    records.emplace_back(isbn, userId, userType);
}

void Library::returnBook(const string &userId, const string &isbn) {
    User* user = findUser(userId);
    Book* book = findBook(isbn);

    if (!user || !book) {
        cout << "There is no such user or book.\n";
        return;
        // throw std::runtime_error("There is no such user or book.\n");
    }
    if (!user->hasBook(isbn)) {
        cout << "User doesn't have this book.\n";
        return;
        // throw std::runtime_error("User doesn't have this book.\n");
    }

    for (auto &record : records) {
        if (record.getUserID() == userId && record.getISBN() == isbn && !record.getReterned()) {
            record.markReturned();
            break;
        }
    }
    user->returnBook(isbn);
    book->setIsAvailable(true);
}

vector<BorrowRecord *> Library::getOverdueBooks() {
    std::vector<BorrowRecord*> recs;
    for (auto &record : records) {
        if (!record.getReterned() && record.isOverdue()) {
            recs.push_back(&record);
        }
    }
    return recs;
}

int Library::getBooksNum() const {
    return books.size();
}

int Library::getUsersNum() const {
    return users.size();
}

int Library::getBorrowedBooksNum() const {
    int count = 0;
    for (auto& pair : books) {
        if (!pair.second.getIsAvailable()) count++;
    }
    // for (auto& book : records) {
    //     if (!book.getReterned()) count++;
    // }
    return count;
}

void Library::showAllBooks() const {
    if (books.size() == 0) {
        cout << "No books available in the library.\n";
        return;
        // throw std::runtime_error("No books available in the library.\n");
    }

    for (const auto& pair : books) {
        pair.second.show();
    }
}

void Library::showAllUsers() const {
    if (users.size() == 0) {
        cout << "No users registered in the library.\n";
        return;
        // throw std::runtime_error("No users registered in the library.\n");
    }

    for (const auto& pair : users) {
        pair.second->printInfo();
        std::cout << "\n-------------------------\n";
    }
}

void Library::showBorrowRecords() {
    if (records.size() == 0) {
        cout << "No borrowing records available.\n";
        return;
        // throw std::runtime_error("No borrowing records available.\n");
    }

    for (const auto& rec : records) {
        Book* book = findBook(rec.getISBN());
        User* user = findUser(rec.getUserID());

        if (!book || !user) {
            cout << "There is no such user or book.\n";
            return;
            // throw std::runtime_error("There is no such user or book.\n");
        }
        std::cout << "Title: " << book->getTitle() << "; ISBN: " << book->getISBN()
        << "\nLast user: " << user->getName() << "; ID: " << user->getId() << "\n";
        rec.printRecords();
        std::cout << "\n-------------------------\n";
    }
}

void Library::showOverdue(const vector<BorrowRecord*> &recs) {
    if (recs.size() == 0) {
        cout << "No overdue books found.\n";
        return;
        // throw std::runtime_error("No borrowing records available.\n");
    }

    for (const auto& rec : recs) {
        Book* book = findBook(rec->getISBN());
        User* user = findUser(rec->getUserID());

        if (!book || !user) {
            continue;
        }
        std::cout << "Title: " << book->getTitle() << "; ISBN: " << book->getISBN()
        << "\nUser: " << user->getName() << "; ID: " << user->getId() << "\n";
        rec->printRecords();
        std::cout << "\n-------------------------\n";
    }
}
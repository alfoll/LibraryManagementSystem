#pragma once

#include <unordered_map>
#include <vector>
#include <memory>
#include <stdexcept>
#include "Records.hpp"
#include "Book.hpp"
#include "User.hpp"
#include "Student.hpp"
#include "Faculty.hpp"
#include "Guest.hpp"

using namespace std;

class Library {
private:
    unordered_map<string, Book> books;
    unordered_map<string, unique_ptr<User>> users;
    vector<BorrowRecord> records;

public:
    // книги
    void addBook(const string& title, const string& author,const string& isbn);
    void removeBook(const string& isbn);
    Book* findBook(const string& isbn);
    std::vector<Book*> searchBooks(const std::string& query);

    // пользователи
    void registerUser(const string& name, const string& id, const string& userType);
    User* findUser(const string& userId);

    // записи книг
    void borrowBook(const string& userId, const string& isbn, const string& userType);
    void returnBook(const string& userId, const string& isbn);
    vector<BorrowRecord*> getOverdueBooks();

    // геттеры
    int getBooksNum() const;
    int getUsersNum() const;
    int getBorrowedBooksNum() const;

    // вывод инфы
    void showAllBooks() const;
    void showAllUsers() const;
    void showBorrowRecords();
    void showOverdue(const vector<BorrowRecord*> &recs);
};
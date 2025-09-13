#include <iostream>
#include "Book.hpp"

Book::Book(const string &title, const string &author, const string &isbn) :
                title(title), author(author), isbn(isbn), isAvailable(true) {
    if (title.empty() || author.empty() || isbn.empty()) {
        throw invalid_argument("Title, author and ISBN cannot be empty\n");
    }
}

string Book::getTitle() const {
    return title;
}

string Book::getAuthor() const {
    return author;
}

string Book::getISBN() const {
    return isbn;
}

bool Book::getIsAvailable() const {
    return isAvailable;
}

void Book::setIsAvailable(bool avail) {
    isAvailable = avail;
}

void Book::show() const {
    std::cout << "Title: " << getTitle() << "\nAuthor: " << getAuthor()
              << "\nISBN: " << getISBN() << "\nAvailable: " << (getIsAvailable() ? "Yes" : "No")
            << "\n-------------------------\n";
}

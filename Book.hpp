#pragma once


#include <string>

using namespace std;

class Book {
private:
    string title;
    string author;
    string isbn;
    bool isAvailable;

public:
    // конструктор
    Book(const string& title, const string& author,const string& isbn);

    //геттеры
    string getTitle() const;
    string getAuthor() const;
    string getISBN() const;
    bool getIsAvailable() const;

    // сеттеры
    void setIsAvailable(bool avail);

    void show() const;

};
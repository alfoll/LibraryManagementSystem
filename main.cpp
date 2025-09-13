#include <iostream>
#include "Library.hpp"
#include <limits>
#include <stdexcept>

using namespace std;


void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
int checkChoice(size_t min, size_t max) {
    int choice;
    while(!(cin >> choice) || choice < min || choice > max) {
        cout << "Error. Choose another option.\n";
        clearInputBuffer();
    }
    clearInputBuffer();
    return choice;
}
string getStringInput(const string& prompt) {
    string input;
    cout << prompt;
    getline(cin, input);
    return input;
}

void mainMenu() {
    cout << "\n=== LIBRARY MANAGEMENT ===\n"
     << "1. Book Management\n"
     << "2. User Management\n"
     << "3. Borrowing Operations\n"
     << "4. Show Library Status\n"
     << "0. Exit\n"
     << "\nEnter your choice: ";
}

void status(Library& library) {
    cout << "\n=== LIBRARY STATUS ===\n"
     << "Total books: " << library.getBooksNum() << "\n"
     << "Borrowed books: " << library.getBorrowedBooksNum() << "\n"
     << "Registered users: " << library.getUsersNum() << "\n";
}

void bookMenu() {
    cout << "\n=== BOOK MANAGEMENT ===\n"
     << "1. Add Book\n"
     << "2. Remove Book\n"
     << "3. Search Books\n"
     << "4. Show All Books\n"
     << "0. Back\n"
     << "\nEnter your choice: ";
}

void userMenu() {
    cout << "\n=== USER MANAGEMENT ===\n"
     << "1. Register User\n"
     << "2. Find User\n"
     << "3. Show All Users\n"
     << "0. Back\n"
     << "\nEnter your choice: ";
}

void borrowingMenu() {
    cout << "\n=== BORROWING OPERATIONS ===\n"
     << "1. Borrow Book\n"
     << "2. Return Book\n"
     << "3. View Overdue Books\n"
     << "4. Show Borrow Records\n"
     << "0. Back\n"
     << "\nEnter your choice: ";

}

void booksManagement(Library& library) {
    bookMenu();

    int choice = checkChoice(0, 4);
    switch (choice) {
        case 1: {
            string title = getStringInput("Enter title: ");
            string author = getStringInput("Enter author: ");
            string isbn = getStringInput("Enter ISBN: ");
            library.addBook(title, author, isbn);
            cout << "Book added successfully!\n";
            break;
        }
        case 2: {
            if (library.getBooksNum() == 0) {
                cout << "Error. There is no book to remove.\n";
                return;
            }
            string isbn = getStringInput("Enter ISBN: ");
            library.removeBook(isbn);
            cout << "Book removed successfully!\n";
            break;
        }
        case 3: {
            if (library.getBooksNum() == 0) {
                cout << "Error. There is no book to search.\n";
                return;
            }
            string query = getStringInput("Enter your query (title/author/ISBN): ");
            auto results = library.searchBooks(query);
            if (results.empty()) {
                cout << "No books found.\n";
            }
            else {
                for (const auto& book : results) book->show();
            }
            break;
        }
        case 4: {
            library.showAllBooks();
            break;
        }
        case 0: {
            return;
        }
    }
}

void userManagement(Library& library) {
    userMenu();

    int choice = checkChoice(0, 3);
    switch (choice) {
        case 1: {
            string name = getStringInput("Enter name: ");
            string id = getStringInput("Enter ID: ");
            string userType = getStringInput("Enter type of the user (Student/Faculty/Guest): ");
            library.registerUser(name, id, userType);
            cout << "User registered successfully!\n";
            break;
        }
        case 2: {
            if (library.getUsersNum() == 0) {
                cout << "Error. There is no user to find.\n";
                return;
            }
            string id = getStringInput("Enter ID: ");
            auto res = library.findUser(id);
            res->printInfo();
            break;
        }
        case 3: {
            library.showAllUsers();
            break;
        }
        case 0: {
            return;
        }
        default:
            return;
    }
}

void borrowingManagement(Library& library) {
    borrowingMenu();

    int choice = checkChoice(0, 4);
    switch (choice) {
        case 1: {
            if (library.getBooksNum() == 0 || library.getUsersNum() == 0) {
                cout << "Error. There is no book to borrow or no user to be able to borrow a book.\n";
                return;
            }
            string isbn = getStringInput("Enter ISBN: ");
            string id = getStringInput("Enter ID: ");
            string userType = getStringInput("Enter type of the user (Student/Faculty/Guest): ");
            library.borrowBook(id, isbn, userType);
            cout << "Book borrowed successfully!\n";
            break;
        }
        case 2: {
            if (library.getBooksNum() == 0 || library.getUsersNum() == 0) {
                cout << "Error. There was no book to borrow or no user to be able to borrow a book. You cannot return a book.\n";
                return;
            }
            if (library.getBorrowedBooksNum() == 0) {
                cout << "Error. There is no borrowed book. You cannot return a book.\n";
                return;
            }
            string isbn = getStringInput("Enter ISBN: ");
            string id = getStringInput("Enter ID: ");
            library.returnBook(id, isbn);
            cout << "Book returned successfully!\n";
            break;
        }
        case 3: {
            if (library.getBooksNum() == 0 || library.getUsersNum() == 0) {
                cout << "Error. There is no book to overdue or no user to be able to overdue a book.\n";
                return;
            }
            if (library.getBorrowedBooksNum() == 0) {
                cout << "Error. There are no overdue books.\n";
                return;
            }
            auto results = library.getOverdueBooks();
            library.showOverdue(results);
            break;
        }
        case 4: {
            library.showBorrowRecords();
            break;
        }
        case 0:
            return;
        default:
            return;
    }
}



int main() {
    Library library;

    while(true) {
        mainMenu();
        int choice = checkChoice(0, 4);

        switch (choice) {
            case 1:
                booksManagement(library);
            break;
            case 2:
                userManagement(library);
            break;
            case 3:
                borrowingManagement(library);
            break;
            case 4:
                status(library);
            break;
            case 0:
                exit(0);
        }
    }

    return 0;
}

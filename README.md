# Library Management System

Console-based library management system implementing OOP principles in C++. This assignment demonstrates understanding of object-oriented programming and data structures.

## 📋 Features

### Book Management
-  Add new books to the library
-  Remove books from the library  
-  Search books by title, author, or ISBN
-  View all available books

### User Management
-  Register different user types (Student, Faculty, Guest)
-  Find users by ID
-  View user information and borrowing history

### Borrowing Operations
-  Borrow books with validation rules
-  Return borrowed books
-  Track overdue books
-  View borrowing records

### User Types & Business Rules
- **Student**: Max 3 books, 14 days borrowing period
- **Faculty**: Max 10 books, 30 days borrowing period  
- **Guest**: Max 1 book, 7 days borrowing period
- Books cannot be borrowed if unavailable
- Users cannot exceed their borrowing limits

Main Menu Options:
Book Management - Add, remove, search, and view books
User Management - Register and manage users
Borrowing Operations - Borrow, return, and track books
Show Library Status - View statistics and status

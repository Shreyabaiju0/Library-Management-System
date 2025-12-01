#ifndef BOOK_H
#define BOOK_H

#include <iostream>
#include <string>
#include <iomanip>

class Book {
public:
    std::string bookID;
    std::string title;
    std::string author;
    int year;
    bool isBorrowed;

    Book(std::string bookID, std::string title, std::string author, int year);

    void display() const;
};

Book::Book(std::string bookID, std::string title, std::string author, int year)
    : bookID(bookID), title(title), author(author), year(year), isBorrowed(false) {}

void Book::display() const {
    std::cout << "| " << std::setw(8) << std::left << bookID
              << " | " << std::setw(30) << std::left << title
              << " | " << std::setw(20) << std::left << author
              << " | " << std::setw(4) << std::right << year
              << " | " << std::setw(10) << (isBorrowed ? "Borrowed" : "Available") << " |" << std::endl;
}

#endif // BOOK_H

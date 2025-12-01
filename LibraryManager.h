#ifndef LIBRARYMANAGER_H
#define LIBRARYMANAGER_H

#include "Book.h"
#include "Member.h"
#include "Transaction.h"
#include <vector>
#include <string>
#include <ctime>
#include <fstream>
#include <sstream>
#include <algorithm>

class LibraryManager {
public:
    std::vector<Book> books;
    std::vector<Member> members;
    std::vector<Transaction> transactions;

    void addBook();
    void addMember();
    void borrowBook();
    void returnBook();
    void displayBorrowingHistory() const;
    void displayBooks() const;
    void displayMembers() const;
    void displayTransactions() const;
    void loadBooks();
    void saveBooks() const;
    void loadMembers();
    void saveMembers() const;
    void loadTransactions();
    void saveTransactions() const;

private:
    std::vector<Book>::iterator findBook(const std::string& bookID);
    std::string getCurrentDate() const;
};

void LibraryManager::addBook() {
    std::string bookID, title, author;
    int year;

    std::cout << "Enter Book ID: ";
    std::cin >> bookID;
    std::cout << "Enter Title: ";
    std::cin.ignore();
    std::getline(std::cin, title);
    std::cout << "Enter Author: ";
    std::getline(std::cin, author);
    std::cout << "Enter Publication Year: ";
    std::cin >> year;

    books.push_back(Book(bookID, title, author, year));
    saveBooks();
}

void LibraryManager::addMember() {
    std::string memberID, name, contact;

    std::cout << "Enter Member ID: ";
    std::cin >> memberID;
    std::cout << "Enter Name: ";
    std::cin.ignore();
    std::getline(std::cin, name);
    std::cout << "Enter Contact Information: ";
    std::getline(std::cin, contact);

    members.push_back(Member(memberID, name, contact));
    saveMembers();
}

void LibraryManager::borrowBook() {
    std::string memberID, bookID;

    std::cout << "Enter Member ID: ";
    std::cin >> memberID;
    std::cout << "Enter Book ID: ";
    std::cin >> bookID;

    auto bookIt = findBook(bookID);
    if (bookIt != books.end() && !bookIt->isBorrowed) {
        std::string date = getCurrentDate();
        bookIt->isBorrowed = true;
        transactions.push_back(Transaction(memberID, bookID, date));
        saveTransactions();
        saveBooks();
        std::cout << "Book borrowed successfully on " << date << "." << std::endl;
    } else {
        std::cout << "Book is either not available or already borrowed." << std::endl;
    }
}

void LibraryManager::returnBook() {
    std::string memberID, bookID;

    std::cout << "Enter Member ID: ";
    std::cin >> memberID;
    std::cout << "Enter Book ID: ";
    std::cin >> bookID;

    auto bookIt = findBook(bookID);
    if (bookIt != books.end() && bookIt->isBorrowed) {
        std::string date = getCurrentDate();
        bookIt->isBorrowed = false;
        for (auto& transaction : transactions) {
            if (transaction.bookID == bookID && transaction.memberID == memberID && transaction.dateReturned.empty()) {
                transaction.returnBook(date);
                break;
            }
        }
        saveTransactions();
        saveBooks();
        std::cout << "Book returned successfully on " << date << "." << std::endl;
    } else {
        std::cout << "Book is either not borrowed or does not exist." << std::endl;
    }
}

void LibraryManager::displayBorrowingHistory() const {
    std::string memberID;
    std::cout << "Enter Member ID: ";
    std::cin >> memberID;

    std::cout << "-------------------------------------------------------------" << std::endl;
    std::cout << "| MemberID | BookID  | Date Borrowed | Date Returned  |" << std::endl;
    std::cout << "-------------------------------------------------------------" << std::endl;
    for (const auto& transaction : transactions) {
        if (transaction.memberID == memberID) {
            transaction.display();
        }
    }
    std::cout << "-------------------------------------------------------------" << std::endl;
}

void LibraryManager::displayBooks() const {
    std::cout << "------------------------------------------------------------------------------------" << std::endl;
    std::cout << "| BookID   | Title                          | Author             | Year | Status      |" << std::endl;
    std::cout << "------------------------------------------------------------------------------------" << std::endl;
    for (const auto& book : books) {
        book.display();
    }
    std::cout << "------------------------------------------------------------------------------------" << std::endl;
}

void LibraryManager::displayMembers() const {
    std::cout << "----------------------------------------------------------------" << std::endl;
    std::cout << "| MemberID | Name                           | Contact             |" << std::endl;
    std::cout << "----------------------------------------------------------------" << std::endl;
    for (const auto& member : members) {
        member.display();
    }
    std::cout << "----------------------------------------------------------------" << std::endl;
}

void LibraryManager::displayTransactions() const {
    std::cout << "-------------------------------------------------------------" << std::endl;
    std::cout << "| MemberID | BookID  | Date Borrowed | Date Returned  |" << std::endl;
    std::cout << "-------------------------------------------------------------" << std::endl;
    for (const auto& transaction : transactions) {
        transaction.display();
    }
    std::cout << "-------------------------------------------------------------" << std::endl;
}

std::vector<Book>::iterator LibraryManager::findBook(const std::string& bookID) {
    return std::find_if(books.begin(), books.end(), [&](const Book& book) { return book.bookID == bookID; });
}

std::string LibraryManager::getCurrentDate() const {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    std::ostringstream oss;
    oss << 1900 + ltm->tm_year << "-" << 1 + ltm->tm_mon << "-" << ltm->tm_mday;
    return oss.str();
}

void LibraryManager::loadBooks() {
    std::ifstream file("books.txt");
    std::string line;
    while (getline(file, line)) {
        std::istringstream iss(line);
        std::string bookID, title, author;
        int year;
        bool isBorrowed;
        iss >> bookID >> title >> author >> year >> isBorrowed;
        books.push_back(Book(bookID, title, author, year));
        books.back().isBorrowed = isBorrowed;
    }
}

void LibraryManager::saveBooks() const {
    std::ofstream file("books.txt");
    for (const auto& book : books) {
        file << book.bookID << " " << book.title << " " << book.author << " " << book.year << " " << book.isBorrowed << std::endl;
    }
}

void LibraryManager::loadMembers() {
    std::ifstream file("members.txt");
    std::string line;
    while (getline(file, line)) {
        std::istringstream iss(line);
        std::string memberID, name, contact;
        iss >> memberID >> name >> contact;
        members.push_back(Member(memberID, name, contact));
    }
}

void LibraryManager::saveMembers() const {
    std::ofstream file("members.txt");
    for (const auto& member : members) {
        file << member.memberID << " " << member.name << " " << member.contact << std::endl;
    }
}

void LibraryManager::loadTransactions() {
    std::ifstream file("transactions.txt");
    std::string line;
    while (getline(file, line)) {
        std::istringstream iss(line);
        std::string memberID, bookID, dateBorrowed, dateReturned;
        iss >> memberID >> bookID >> dateBorrowed >> dateReturned;
        transactions.push_back(Transaction(memberID, bookID, dateBorrowed));
        if (!dateReturned.empty()) {
            transactions.back().returnBook(dateReturned);
        }
    }
}

void LibraryManager::saveTransactions() const {
    std::ofstream file("transactions.txt");
    for (const auto& transaction : transactions) {
        file << transaction.memberID << " " << transaction.bookID << " " << transaction.dateBorrowed << " " << transaction.dateReturned << std::endl;
    }
}

#endif // LIBRARYMANAGER_H

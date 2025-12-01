#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <iostream>
#include <string>
#include <iomanip>

class Transaction {
public:
    std::string memberID;
    std::string bookID;
    std::string dateBorrowed;
    std::string dateReturned;

    Transaction(std::string memberID, std::string bookID, const std::string& dateBorrowed);

    void returnBook(const std::string& date);
    void display() const;
};

Transaction::Transaction(std::string memberID, std::string bookID, const std::string& dateBorrowed)
    : memberID(memberID), bookID(bookID), dateBorrowed(dateBorrowed), dateReturned("") {}

void Transaction::returnBook(const std::string& date) {
    dateReturned = date;
}

void Transaction::display() const {
    std::cout << "| " << std::setw(8) << std::left << memberID
              << " | " << std::setw(8) << std::left << bookID
              << " | " << std::setw(12) << std::left << dateBorrowed
              << " | " << std::setw(12) << std::left << (dateReturned.empty() ? "Not Returned" : dateReturned)
              << " |" << std::endl;
}

#endif // TRANSACTION_H

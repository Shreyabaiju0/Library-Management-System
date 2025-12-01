#ifndef MEMBER_H
#define MEMBER_H

#include <iostream>
#include <string>
#include <iomanip>

class Member {
public:
    std::string memberID;
    std::string name;
    std::string contact;

    Member(std::string memberID, std::string name, std::string contact);

    void display() const;
};

Member::Member(std::string memberID, std::string name, std::string contact)
    : memberID(memberID), name(name), contact(contact) {}

void Member::display() const {
    std::cout << "| " << std::setw(8) << std::left << memberID
              << " | " << std::setw(30) << std::left << name
              << " | " << std::setw(20) << std::left << contact
              << " |" << std::endl;
}

#endif // MEMBER_H

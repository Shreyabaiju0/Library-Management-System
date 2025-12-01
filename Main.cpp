#include "Book.h"
#include "Member.h"
#include "Transaction.h"
#include "LibraryManager.h"

int main() {
    LibraryManager manager;
    manager.loadBooks();
    manager.loadMembers();
    manager.loadTransactions();

    int choice;
    do {
        std::cout << "\n--------------------------------------" << std::endl;
        std::cout << "   Gyaan Ghar (House of Knowledge)" << std::endl;
        std::cout << "Kolkata                  +9131345678" << std::endl;
        std::cout << "----- Library Management System -----" << std::endl;
        std::cout << "1. Add Book" << std::endl;
        std::cout << "2. Add Member" << std::endl;
        std::cout << "3. Borrow Book" << std::endl;
        std::cout << "4. Return Book" << std::endl;
        std::cout << "5. Display Borrowing History" << std::endl;
        std::cout << "6. Display Books" << std::endl;
        std::cout << "7. Display Members" << std::endl;
        std::cout << "8. Display Transactions" << std::endl;
        std::cout << "9. Exit" << std::endl;
        std::cout << "--------------------------------------\n" << std::endl;
        std::cout << "Enter your choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1:
                manager.addBook();
                break;
            case 2:
                manager.addMember();
                break;
            case 3:
                manager.borrowBook();
                break;
            case 4:
                manager.returnBook();
                break;
            case 5:
                manager.displayBorrowingHistory();
                break;
            case 6:
                manager.displayBooks();
                break;
            case 7:
                manager.displayMembers();
                break;
            case 8:
                manager.displayTransactions();
                break;
            case 9:
                std::cout << "Exiting the program." << std::endl;
                break;
            default:
                std::cout << "Invalid choice. Please try again." << std::endl;
                break;
        }
    } while (choice != 9);

    return 0;
}

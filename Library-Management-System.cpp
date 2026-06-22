#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>

// ==========================================
// BOOK CLASS
// ==========================================
class Book
{
private:
    int id;
    std::string title;
    std::string author;
    bool isIssued;

public:
    Book(int bookId, std::string bookTitle, std::string bookAuthor)
        : id(bookId), title(bookTitle), author(bookAuthor), isIssued(false) {}

    int getId() const { return id; }
    std::string getTitle() const { return title; }
    std::string getAuthor() const { return author; }
    bool getIssuedStatus() const { return isIssued; }

    void issueBook() { isIssued = true; }
    void returnBook() { isIssued = false; }

    void displayBook() const
    {
        std::cout << std::left << std::setw(10) << id
                  << std::setw(25) << title
                  << std::setw(25) << author
                  << (isIssued ? "Issued" : "Available") << "\n";
    }
};

// ==========================================
// MEMBER CLASS
// ==========================================
class Member
{
private:
    int id;
    std::string name;

public:
    Member(int memberId, std::string memberName)
        : id(memberId), name(memberName) {}

    int getId() const { return id; }
    std::string getName() const { return name; }

    void displayMember() const
    {
        std::cout << std::left << std::setw(10) << id
                  << name << "\n";
    }
};

// ==========================================
// LIBRARY MANAGEMENT CLASS
// ==========================================
class Library
{
private:
    std::vector<Book> books;
    std::vector<Member> members;

    // Helper helper function for case-insensitive search
    std::string toLower(std::string str) const
    {
        std::transform(str.begin(), str.end(), str.begin(), ::tolower);
        return str;
    }

public:
    void addBook(int id, const std::string &title, const std::string &author)
    {
        for (const auto &book : books)
        {
            if (book.getId() == id)
            {
                std::cout << "\n[Error] Book ID already exists!\n";
                return;
            }
        }
        books.emplace_back(id, title, author);
        std::cout << "\n[Success] Book added successfully.\n";
    }

    void addMember(int id, const std::string &name)
    {
        for (const auto &member : members)
        {
            if (member.getId() == id)
            {
                std::cout << "\n[Error] Member ID already exists!\n";
                return;
            }
        }
        members.emplace_back(id, name);
        std::cout << "\n[Success] Member added successfully.\n";
    }

    void searchBook(const std::string &query) const
    {
        std::string lowerQuery = toLower(query);
        bool found = false;

        std::cout << "\n---------------- Search Results ----------------\n";
        std::cout << std::left << std::setw(10) << "Book ID" << std::setw(25) << "Title" << std::setw(25) << "Author" << "Status\n";
        std::cout << "------------------------------------------------\n";

        for (const auto &book : books)
        {
            if (toLower(book.getTitle()).find(lowerQuery) != std::string::npos ||
                toLower(book.getAuthor()).find(lowerQuery) != std::string::npos)
            {
                book.displayBook();
                found = true;
            }
        }

        if (!found)
        {
            std::cout << "No books found matching the search criteria.\n";
        }
        std::cout << "------------------------------------------------\n";
    }

    void issueBook(int bookId, int memberId)
    {
        // Verify member exists
        bool memberExists = false;
        for (const auto &member : members)
        {
            if (member.getId() == memberId)
            {
                memberExists = true;
                break;
            }
        }

        if (!memberExists)
        {
            std::cout << "\n[Error] Member ID not found!\n";
            return;
        }

        // Find and issue book
        for (auto &book : books)
        {
            if (book.getId() == bookId)
            {
                if (book.getIssuedStatus())
                {
                    std::cout << "\n[Error] Book is already issued to someone else.\n";
                    return;
                }
                book.issueBook();
                std::cout << "\n[Success] Book ID " << bookId << " successfully issued to Member ID " << memberId << ".\n";
                return;
            }
        }
        std::cout << "\n[Error] Book ID not found!\n";
    }

    void returnBook(int bookId)
    {
        for (auto &book : books)
        {
            if (book.getId() == bookId)
            {
                if (!book.getIssuedStatus())
                {
                    std::cout << "\n[Notice] Book was not issued.\n";
                    return;
                }
                book.returnBook();
                std::cout << "\n[Success] Book ID " << bookId << " returned successfully.\n";
                return;
            }
        }
        std::cout << "\n[Error] Book ID not found!\n";
    }

    void displayAllBooks() const
    {
        if (books.empty())
        {
            std::cout << "\nNo books available in the library.\n";
            return;
        }
        std::cout << "\n---------------- Library Books ----------------\n";
        std::cout << std::left << std::setw(10) << "Book ID" << std::setw(25) << "Title" << std::setw(25) << "Author" << "Status\n";
        std::cout << "------------------------------------------------\n";
        for (const auto &book : books)
        {
            book.displayBook();
        }
        std::cout << "------------------------------------------------\n";
    }
};

// ==========================================
// MAIN FUNCTION
// ==========================================
int main()
{
    Library library;
    int choice;

    // Seeding some initial professional data
    library.addBook(101, "The C++ Programming Language", "Bjarne Stroustrup");
    library.addBook(102, "Clean Code", "Robert C. Martin");
    library.addBook(103, "Design Patterns", "Erich Gamma");
    library.addMember(1, "Alice Smith");
    library.addMember(2, "Bob Jones");

    do
    {
        std::cout << "\n===== SYSTEM MENU =====\n";
        std::cout << "1. Add New Book\n";
        std::cout << "2. Add New Member\n";
        std::cout << "3. Issue a Book\n";
        std::cout << "4. Return a Book\n";
        std::cout << "5. Search Book (Title/Author)\n";
        std::cout << "6. Display All Books\n";
        std::cout << "7. Exit\n";
        std::cout << "Enter your choice: ";

        while (!(std::cin >> choice))
        {
            std::cout << "Invalid input. Please enter a number: ";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
        }

        std::cin.ignore(); // clear newline character from buffer

        switch (choice)
        {
        case 1:
        {
            int id;
            std::string title, author;
            std::cout << "Enter Book ID (Integer): ";
            std::cin >> id;
            std::cin.ignore();
            std::cout << "Enter Book Title: ";
            std::getline(std::cin, title);
            std::cout << "Enter Book Author: ";
            std::getline(std::cin, author);
            library.addBook(id, title, author);
            break;
        }
        case 2:
        {
            int id;
            std::string name;
            std::cout << "Enter Member ID (Integer): ";
            std::cin >> id;
            std::cin.ignore();
            std::cout << "Enter Member Name: ";
            std::getline(std::cin, name);
            library.addMember(id, name);
            break;
        }
        case 3:
        {
            int bId, mId;
            std::cout << "Enter Book ID to issue: ";
            std::cin >> bId;
            std::cout << "Enter Member ID: ";
            std::cin >> mId;
            library.issueBook(bId, mId);
            break;
        }
        case 4:
        {
            int bId;
            std::cout << "Enter Book ID to return: ";
            std::cin >> bId;
            library.returnBook(bId);
            break;
        }
        case 5:
        {
            std::string query;
            std::cout << "Enter Title or Author keyword to search: ";
            std::getline(std::cin, query);
            library.searchBook(query);
            break;
        }
        case 6:
            library.displayAllBooks();
            break;
        case 7:
            std::cout << "\nThank you for using the Library Management System!\n";
            break;
        default:
            std::cout << "\nInvalid choice! Please try again.\n";
        }
    } while (choice != 7);

    return 0;
}

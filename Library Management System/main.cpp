#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

#include "Library.h"

using namespace std;

static string readLine(const string& prompt) {
    cout << prompt;
    string s;
    getline(cin, s);
    return s;
}

static int readInt(const string& prompt) {
    while (true) {
        string s = readLine(prompt);
        try {
            size_t pos;
            int v = stoi(s, &pos);
            if (pos == s.size()) return v;
        } catch (...) {
        }
        cout << "Please enter a valid whole number.\n";
    }
}

static void printBooks(const vector<Book>& books) {
    if (books.empty()) {
        cout << "No books found.\n";
        return;
    }
    cout << left << setw(6) << "ID" << setw(28) << "Title" << setw(20) << "Author"
         << "Status\n";
    cout << string(70, '-') << "\n";
    for (const Book& b : books) {
        cout << left << setw(6) << b.id << setw(28) << b.title.substr(0, 26) << setw(20)
             << b.author.substr(0, 18)
             << (b.issued ? "Issued to " + b.issuedTo : "Available") << "\n";
    }
}

static void addBook(Library& lib) {
    int id = readInt("Book ID: ");
    string title = readLine("Title: ");
    string author = readLine("Author: ");
    cout << (lib.addBook(id, title, author)
                 ? "Book added.\n"
                 : "Could not add: ID already exists or a field is empty.\n");
}

static void issueBook(Library& lib) {
    int id = readInt("Book ID to issue: ");
    string member = readLine("Member name: ");
    switch (lib.issueBook(id, member)) {
        case Library::IssueResult::Ok:
            cout << "Book issued. Due in " << Library::LOAN_DAYS << " days.\n";
            break;
        case Library::IssueResult::NotFound: cout << "Book not found.\n"; break;
        case Library::IssueResult::AlreadyIssued: cout << "Book is already issued.\n"; break;
        case Library::IssueResult::InvalidMember: cout << "Member name cannot be empty.\n"; break;
    }
}

static void returnBook(Library& lib) {
    int id = readInt("Book ID to return: ");
    double fine = lib.returnBook(id);
    if (fine < 0) {
        cout << "Book not found or not currently issued.\n";
    } else if (fine == 0) {
        cout << "Book returned. No fine.\n";
    } else {
        cout << "Book returned late. Fine: Rs " << fixed << setprecision(2) << fine << "\n";
    }
}

int main() {
    Library lib("books.txt");
    cout << "=== Library Management System ===\n";
    while (true) {
        cout << "\n1. Add book\n2. View all books\n3. Search\n4. Issue book\n"
                "5. Return book\n6. View issued books\n7. Remove book\n0. Exit\n";
        int choice = readInt("Choose an option: ");
        switch (choice) {
            case 1: addBook(lib); break;
            case 2: printBooks(lib.allBooks()); break;
            case 3: printBooks(lib.search(readLine("Search title or author: "))); break;
            case 4: issueBook(lib); break;
            case 5: returnBook(lib); break;
            case 6: printBooks(lib.issuedBooks()); break;
            case 7: {
                int id = readInt("Book ID to remove: ");
                cout << (lib.removeBook(id) ? "Book removed.\n"
                                            : "Cannot remove: not found or currently issued.\n");
                break;
            }
            case 0: cout << "Goodbye!\n"; return 0;
            default: cout << "Invalid option, try again.\n";
        }
    }
}

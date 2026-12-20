#include <cstdio>
#include <iostream>

#include "Library.h"

static int passed = 0, failed = 0;

#define CHECK(name, cond)                                  \
    do {                                                   \
        if (cond) { passed++; std::cout << "PASS  " << name << "\n"; } \
        else { failed++; std::cout << "FAIL  " << name << "\n"; }      \
    } while (0)

int main() {
    const std::string file = "test_books.txt";
    std::remove(file.c_str());
    const std::time_t day = 60 * 60 * 24;
    const std::time_t t0 = 1000000000;

    {
        Library lib(file);
        CHECK("add book", lib.addBook(1, "The Alchemist", "Paulo Coelho"));
        CHECK("add second book", lib.addBook(2, "Clean Code", "Robert Martin"));
        CHECK("duplicate ID rejected", !lib.addBook(1, "Other", "Someone"));
        CHECK("empty title rejected", !lib.addBook(3, "  ", "Someone"));
        CHECK("count is 2", lib.count() == 2);

        CHECK("search by title (case-insensitive)", lib.search("clean").size() == 1);
        CHECK("search by author", lib.search("coelho").size() == 1);
        CHECK("search with no match", lib.search("zzz").empty());

        CHECK("issue book", lib.issueBook(1, "Asha", t0) == Library::IssueResult::Ok);
        CHECK("cannot issue twice", lib.issueBook(1, "Ravi", t0) == Library::IssueResult::AlreadyIssued);
        CHECK("issue missing book", lib.issueBook(99, "Asha", t0) == Library::IssueResult::NotFound);
        CHECK("issue needs member name", lib.issueBook(2, " ", t0) == Library::IssueResult::InvalidMember);
        CHECK("issued list has 1 book", lib.issuedBooks().size() == 1);
        CHECK("cannot remove issued book", !lib.removeBook(1));

        CHECK("return on time has no fine", lib.returnBook(1, t0 + 10 * day) == 0.0);
        CHECK("return again fails", lib.returnBook(1, t0 + 11 * day) == -1);

        lib.issueBook(1, "Asha", t0);
        CHECK("late return: 6 days late = 12.0", lib.returnBook(1, t0 + 20 * day) == 12.0);

        CHECK("remove available book", lib.removeBook(2));
        CHECK("remove missing book fails", !lib.removeBook(2));
    }

    {   // data persists after the object is destroyed and recreated
        Library lib(file);
        CHECK("data persists after reload", lib.count() == 1 && lib.find(1) != nullptr);
    }

    std::remove(file.c_str());
    std::cout << "\n" << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}

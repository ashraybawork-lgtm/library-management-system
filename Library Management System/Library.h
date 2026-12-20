#ifndef LIBRARY_H
#define LIBRARY_H

#include <algorithm>
#include <cctype>
#include <ctime>
#include <fstream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

// ---------- Book ----------
class Book {
public:
    int id;
    std::string title;
    std::string author;
    bool issued = false;
    std::string issuedTo;
    std::time_t issueDate = 0;

    Book() = default;
    Book(int id, std::string title, std::string author)
        : id(id), title(std::move(title)), author(std::move(author)) {}
};

// ---------- Library ----------
class Library {
public:
    enum class IssueResult { Ok, NotFound, AlreadyIssued, InvalidMember };

    static constexpr int LOAN_DAYS = 14;
    static constexpr double FINE_PER_DAY = 2.0;  // fine per day after due date

    explicit Library(std::string filename = "books.txt") : filename_(std::move(filename)) {
        load();
    }

    bool addBook(int id, const std::string& title, const std::string& author) {
        if (id <= 0 || trim(title).empty() || trim(author).empty()) return false;
        if (books_.count(id)) return false;  // duplicate ID
        books_[id] = Book(id, clean(title), clean(author));
        save();
        return true;
    }

    // A book that is currently issued cannot be removed.
    bool removeBook(int id) {
        auto it = books_.find(id);
        if (it == books_.end() || it->second.issued) return false;
        books_.erase(it);
        save();
        return true;
    }

    IssueResult issueBook(int id, const std::string& member, std::time_t now = std::time(nullptr)) {
        if (trim(member).empty()) return IssueResult::InvalidMember;
        auto it = books_.find(id);
        if (it == books_.end()) return IssueResult::NotFound;
        if (it->second.issued) return IssueResult::AlreadyIssued;
        it->second.issued = true;
        it->second.issuedTo = clean(member);
        it->second.issueDate = now;
        save();
        return IssueResult::Ok;
    }

    // Returns the fine (>= 0), or -1 if the book does not exist or is not issued.
    double returnBook(int id, std::time_t now = std::time(nullptr)) {
        auto it = books_.find(id);
        if (it == books_.end() || !it->second.issued) return -1;
        double fine = calculateFine(it->second.issueDate, now);
        it->second.issued = false;
        it->second.issuedTo.clear();
        it->second.issueDate = 0;
        save();
        return fine;
    }

    static double calculateFine(std::time_t issueDate, std::time_t now) {
        long daysKept = static_cast<long>((now - issueDate) / (60 * 60 * 24));
        long lateDays = daysKept - LOAN_DAYS;
        return lateDays > 0 ? lateDays * FINE_PER_DAY : 0.0;
    }

    // Case-insensitive search in title or author.
    std::vector<Book> search(const std::string& keyword) const {
        std::vector<Book> result;
        std::string k = toLower(keyword);
        for (const auto& pair : books_) {
            const Book& b = pair.second;
            if (toLower(b.title).find(k) != std::string::npos ||
                toLower(b.author).find(k) != std::string::npos) {
                result.push_back(b);
            }
        }
        return result;
    }

    std::vector<Book> allBooks() const {
        std::vector<Book> result;
        for (const auto& pair : books_) result.push_back(pair.second);
        return result;
    }

    std::vector<Book> issuedBooks() const {
        std::vector<Book> result;
        for (const auto& pair : books_)
            if (pair.second.issued) result.push_back(pair.second);
        return result;
    }

    const Book* find(int id) const {
        auto it = books_.find(id);
        return it == books_.end() ? nullptr : &it->second;
    }

    size_t count() const { return books_.size(); }

private:
    std::map<int, Book> books_;  // sorted by ID
    std::string filename_;

    static std::string trim(const std::string& s) {
        size_t a = s.find_first_not_of(" \t\r\n");
        if (a == std::string::npos) return "";
        size_t b = s.find_last_not_of(" \t\r\n");
        return s.substr(a, b - a + 1);
    }

    // Trim and remove the file delimiter so it can't corrupt the data file.
    static std::string clean(const std::string& s) {
        std::string t = trim(s);
        std::replace(t.begin(), t.end(), '|', ' ');
        return t;
    }

    static std::string toLower(std::string s) {
        std::transform(s.begin(), s.end(), s.begin(),
                       [](unsigned char c) { return std::tolower(c); });
        return s;
    }

    void save() const {
        std::ofstream out(filename_);
        for (const auto& pair : books_) {
            const Book& b = pair.second;
            out << b.id << '|' << b.title << '|' << b.author << '|' << b.issued << '|'
                << b.issuedTo << '|' << static_cast<long long>(b.issueDate) << '\n';
        }
    }

    void load() {
        std::ifstream in(filename_);
        std::string line;
        while (std::getline(in, line)) {
            std::stringstream ss(line);
            std::string f[6];
            bool ok = true;
            for (int i = 0; i < 6; i++) {
                if (!std::getline(ss, f[i], '|')) { ok = false; break; }
            }
            if (!ok) continue;  // skip damaged lines
            try {
                Book b(std::stoi(f[0]), f[1], f[2]);
                b.issued = (f[3] == "1");
                b.issuedTo = f[4];
                b.issueDate = static_cast<std::time_t>(std::stoll(f[5]));
                books_[b.id] = b;
            } catch (...) {
                continue;
            }
        }
    }
};

#endif

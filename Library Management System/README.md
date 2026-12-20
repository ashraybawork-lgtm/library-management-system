# Library Management System (C++)

A console-based application to manage a library's books, built with modern C++ (C++17) and object-oriented design. No external libraries are needed.

## Features
- Add and remove books
- Search by title or author (case-insensitive)
- Issue books to members and return them
- Automatic late fine: Rs 2 per day after a 14-day loan period
- View all books or only issued books
- Data saved to `books.txt`, so records persist between runs
- Input validation (duplicate IDs, empty fields, invalid numbers)
- Automated test suite (20 tests)

## Concepts used
- **OOP:** `Book` and `Library` classes, encapsulation, `enum class` for results
- **STL:** `std::map` (books sorted by ID), `std::vector`, `std::string`, algorithms (`transform`, `replace`)
- **File handling:** `ifstream` / `ofstream` with a delimiter-based format
- **Time handling:** `std::time_t` for issue dates and fine calculation
- **Error handling:** input validation and safe parsing with try/catch

## Project structure
```
Library.h    Book and Library classes (all logic)
main.cpp     Console menu (user interface)
test.cpp     Automated tests
```

## How to build and run
Requires a C++17 compiler (g++ / MinGW / MSVC).

```bash
g++ -std=c++17 -o library main.cpp
./library          # on Windows: library.exe
```

## How to run the tests
```bash
g++ -std=c++17 -o tests test.cpp
./tests            # on Windows: tests.exe
```

## Sample output
```
ID    Title                       Author              Status
----------------------------------------------------------------------
1     The Alchemist               Paulo Coelho        Issued to Asha
2     Clean Code                  Robert Martin       Available
```

## Future improvements
- Member accounts with borrowing limits
- Replace the text file with an SQLite database
- Reservation queue for issued books
- GUI using Qt

## Author
Ashray - [GitHub](https://github.com/ashraybawork-lgtm) | [LinkedIn](https://www.linkedin.com/in/ashray-ba-2079b5388)

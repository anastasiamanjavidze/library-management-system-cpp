# Library Management System
This is an object-oriented C++ console application for managing different types of library items.
The system supports books, magazines, DVDs, and research papers. It uses inheritance, polymorphism, file handling, smart pointers, and STL containers.

## Features
- Add different types of library items
- Display all stored items
- Search items by ID or title
- Borrow and return items
- Track availability status
- Calculate late fees
- Save and load library data from a text file
- Generate reports
- Sort and manage items using STL containers

## Item Types
The system supports the following item types:
- Book
- Magazine
- DVD
- Research Paper

Each item type has its own specific information. For example, books have page count and genre, DVDs have duration and age rating, and research papers have journal and DOI information.

## Technologies Used
- C++
- Object-Oriented Programming
- Inheritance
- Polymorphism
- Abstract classes
- File input/output
- STL containers
- Smart pointers
- Exception handling

## Project Structure
- `main.cpp` - program entry point and menu loop
- `LibraryItem.h` / `LibraryItem.cpp` - abstract base class for all library items
- `Book.h` / `Book.cpp` - book item class
- `Magazine.h` / `Magazine.cpp` - magazine item class
- `DVD.h` / `DVD.cpp` - DVD item class
- `ResearchPaper.h` / `ResearchPaper.cpp` - research paper item class
- `Library.h` / `Library.cpp` - main library operations such as adding, searching, sorting, borrowing, returning, saving/loading, and reports
- `Utils.h` / `Utils.cpp` - input validation and date helper functions
- `library_data.txt` - sample data file used for loading and saving items

## Build
Requires a C++20-compatible compiler because the project uses `std::map::contains`.

### Using g++
```bash
g++ -std=c++20 main.cpp Library.cpp LibraryItem.cpp Book.cpp Magazine.cpp DVD.cpp ResearchPaper.cpp Utils.cpp -o library
./library
```

### Using Visual Studio
Open the project in Visual Studio and set the C++ language standard to:

```text
ISO C++20 Standard (/std:c++20)
```
Then build and run the project.

## Data File
The project uses `library_data.txt` to store sample library items.
This allows the program to load existing items when it starts and save updated data after changes.

## Project Purpose
This project was created to practice object-oriented programming concepts in C++, including inheritance, polymorphism, file handling, dynamic memory management, input validation, and working with STL containers.

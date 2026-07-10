#include "Book.h"
#include <iostream>

using namespace std;

// default constructor
Book::Book() : pages(0), genre("") {

}

// parameterized constructor
Book::Book(int id, const string& title, const string& author, int year, int pages, const string& genre)
    : LibraryItem(id, title, author, year), pages(pages), genre(genre) {

}

// destructor
Book::~Book() {}

// getters
string Book::getType() const {
    return "Book";
}
double Book::lateFee(int days) const {
    return days * 0.50;
}
void Book::display(ostream& out) const {
    printBase(out);
    out << "Pages: " << pages << "\n"
        << "Genre: " << genre << "\n"
        << "Fee: 0.50 GEL per day" << endl;
}

// converts data to the correct file format
void Book::saveToFile(ofstream& out) const {
    out << "Book|" << id << "|" << title << "|" << creator << "|" << year << "|" << available << "|" << pages << "|" << genre;

    // if borrowed, extra data is added
    if (!available) out << "|" << borrowerName << "|" << borrowDate;
    out << endl;
}

// creates object from user input
unique_ptr<LibraryItem> Book::createFromInput(int id) {
    string title = readNonEmpty("Enter title: ");
    string author = readNonEmpty("Enter author: ");
    int year = readYear("Enter year: ");
    int pages = readPositiveInt("Enter pages: ");
    string genre = readNonEmpty("Enter genre: ");

    return make_unique<Book>(id, title, author, year, pages, genre);
}

// we use unique_ptr to manage dynamic memory better: it prevents memory leaks
// and automatically destroys the object once it goes out of scope
unique_ptr<LibraryItem> Book::fromFileLine(const vector<string>& f) {
    if (f.size() < 7) throw invalid_argument("not enough fields!");
    // f is a vector of strings; stoi converts the numeric fields back to int
    auto b = make_unique<Book>(stoi(f[0]), f[1], f[2], stoi(f[3]), stoi(f[5]), f[6]);
    if (stoi(f[4]) == 0) {
        if (f.size() < 9) throw invalid_argument("No data about borrower!");
        b->available = false;
        b->borrowerName = f[7];
        b->borrowDate = f[8];
    }
    return b;
}
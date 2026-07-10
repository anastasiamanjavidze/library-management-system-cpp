#include "LibraryItem.h"
#include <iostream>

using namespace std;

// default constructor
LibraryItem::LibraryItem() : id(0), title(""), creator(""), year(0), available(true) {

}

// parameterized constructor
LibraryItem::LibraryItem(int id, const string& title, const string& creator, int year)
    : id(id), title(title), creator(creator), year(year), available(true) {

}

// getters
int LibraryItem::getId() const {
    return id;
}
string LibraryItem::getTitle() const {
    return title;
}
string LibraryItem::getCreator() const {
    return creator;
}
int LibraryItem::getYear() const {
    return year;
}
bool LibraryItem::isAvailable() const {
    return available;
}
string LibraryItem::getBorrower() const {
    return borrowerName;
}
string LibraryItem::getBorrowDate() const {
    return borrowDate;
}

void LibraryItem::borrowItem(const string& name, const string& date) {
    if (!available) throw runtime_error("item is not available");
    borrowerName = name;
    borrowDate = date;
    available = false;
}

void LibraryItem::returnItem() {
    if (available) throw runtime_error("item is available");
    // clears borrow data since the item no longer has a borrower
    borrowerName.clear();
    borrowDate.clear();
    available = true;
}

// operator overloading
bool LibraryItem::operator<(const LibraryItem& other) const {
    return year < other.year;
}

bool LibraryItem::operator==(const LibraryItem& other) const {
    return id == other.id;
}

void LibraryItem::printBase(ostream& out) const {
    out << "Type: " << getType() << "\n"
        << "ID: " << id << "\n"
        << "Title: " << title << "\n"
        << "Creator: " << creator << "\n"
        << "Year: " << year << "\n"
        << "Status: ";

    if (available) {
        out << "Available" << endl;
    }
    else {
        out << "Borrowed by " << borrowerName << " on date " << borrowDate << endl;
    }
}

ostream& operator<<(ostream& out, const LibraryItem& item) {
    item.printBase(out);
    return out;
}
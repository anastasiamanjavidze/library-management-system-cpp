#include "Magazine.h"
#include <iostream>

using namespace std;

Magazine::Magazine() : issueNumber(0), month("") {

}

Magazine::Magazine(int id, const string& title, const string& publisher, int year, int issue, const string& month)
    : LibraryItem(id, title, publisher, year), issueNumber(issue), month(month) {

}

Magazine::~Magazine() {}

string Magazine::getType() const {
    return "Magazine";
}

double Magazine::lateFee(int days) const {
    return days * 0.30;
}

void Magazine::display(ostream& out) const {
    printBase(out);
    out << "Issue: " << issueNumber << "\n"
        << "Month: " << month << "\n"
        << "Fee: 0.30 GEL per day" << endl;
}

// converts data to the correct file format
void Magazine::saveToFile(ofstream& out) const {
    out << "Magazine|" << id << "|" << title << "|" << creator << "|" << year << "|" << available << "|" << issueNumber << "|" << month;

    // if borrowed, extra data is added
    if (!available) out << "|" << borrowerName << "|" << borrowDate;
    out << endl;
}

// creates object from user input
unique_ptr<LibraryItem> Magazine::createFromInput(int id) {
    string title = readNonEmpty("Enter title: ");
    string publisher = readNonEmpty("Enter publisher: ");
    int year = readYear("Enter year: ");
    int issue = readPositiveInt("Enter issue number: ");
    string month = readNonEmpty("Enter month: ");

    return make_unique<Magazine>(id, title, publisher, year, issue, month);
}

// converts file lines into Magazine objects
unique_ptr<LibraryItem> Magazine::fromFileLine(const vector<string>& f) {
    if (f.size() < 7) throw invalid_argument("not enough fields!");
    auto m = make_unique<Magazine>(stoi(f[0]), f[1], f[2], stoi(f[3]), stoi(f[5]), f[6]);
    if (stoi(f[4]) == 0) {
        if (f.size() < 9) throw invalid_argument("No data about borrower!");
        m->available = false;
        m->borrowerName = f[7];
        m->borrowDate = f[8];
    }
    return m;
}
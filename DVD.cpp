#include "DVD.h"
#include <iostream>

using namespace std;

DVD::DVD() : duration(0), ageRating("") {}

DVD::DVD(int id, const string& title, const string& director, int year, int duration, const string& ageRating)
    : LibraryItem(id, title, director, year), duration(duration), ageRating(ageRating) {
}

DVD::~DVD() {}

string DVD::getType() const {
    return "DVD";
}

double DVD::lateFee(int days) const {
    return days * 1.00;
}

void DVD::display(ostream& out) const {
    printBase(out);
    out << "Duration: " << duration << "\n"
        << "Age Rating: " << ageRating << "\n"
        << "Fee: 1.00 GEL per day" << endl;
}

// converts data to the correct file format
void DVD::saveToFile(ofstream& out) const {
    out << "DVD|" << id << "|" << title << "|" << creator << "|" << year << "|" << available << "|" << duration << "|" << ageRating;

    // if borrowed, extra data is added
    if (!available) out << "|" << borrowerName << "|" << borrowDate;
    out << endl;
}

// creates object from user input
unique_ptr<LibraryItem> DVD::createFromInput(int id) {
    string title = readNonEmpty("Enter title: ");
    string director = readNonEmpty("Enter director: ");
    int year = readYear("Enter year: ");
    int duration = readPositiveInt("Enter duration (minutes): ");
    string ageRating = readNonEmpty("Enter age rating: ");

    return make_unique<DVD>(id, title, director, year, duration, ageRating);
}

// converts file lines into DVD objects
unique_ptr<LibraryItem> DVD::fromFileLine(const vector<string>& f) {
    if (f.size() < 7) throw invalid_argument("not enough fields!");
    auto d = make_unique<DVD>(stoi(f[0]), f[1], f[2], stoi(f[3]), stoi(f[5]), f[6]);
    if (stoi(f[4]) == 0) {
        if (f.size() < 9) throw invalid_argument("No data about borrower!");
        d->available = false;
        d->borrowerName = f[7];
        d->borrowDate = f[8];
    }
    return d;
}
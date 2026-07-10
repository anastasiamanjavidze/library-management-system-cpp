#include "ResearchPaper.h"
#include <iostream>

using namespace std;

ResearchPaper::ResearchPaper() : journal(""), doi("") {}

ResearchPaper::ResearchPaper(int id, const string& title, const string& author, int year, const string& journal, const string& doi)
    : LibraryItem(id, title, author, year), journal(journal), doi(doi) {
}

ResearchPaper::~ResearchPaper() {}

string ResearchPaper::getType() const {
    return "ResearchPaper";
}

double ResearchPaper::lateFee(int days) const {
    return days * 0.20;
}

void ResearchPaper::display(ostream& out) const {
    printBase(out);
    out << "Journal: " << journal << "\n"
        << "DOI: " << doi << "\n"
        << "Fee: 0.20 GEL per day" << endl;
}

// converts data to the correct file format
void ResearchPaper::saveToFile(ofstream& out) const {
    out << "ResearchPaper|" << id << "|" << title << "|" << creator << "|" << year << "|" << available << "|" << journal << "|" << doi;

    // if borrowed, extra data is added
    if (!available) out << "|" << borrowerName << "|" << borrowDate;
    out << endl;
}

// creates object from user input
unique_ptr<LibraryItem> ResearchPaper::createFromInput(int id) {
    string title = readNonEmpty("Enter title: ");
    string author = readNonEmpty("Enter author: ");
    int year = readYear("Enter year: ");
    string journal = readNonEmpty("Enter journal/conference: ");
    string doi = readNonEmpty("Enter DOI: ");

    return make_unique<ResearchPaper>(id, title, author, year, journal, doi);
}

// converts file lines into ResearchPaper objects
unique_ptr<LibraryItem> ResearchPaper::fromFileLine(const vector<string>& f) {
    if (f.size() < 7) throw invalid_argument("not enough fields!");
    auto r = make_unique<ResearchPaper>(stoi(f[0]), f[1], f[2], stoi(f[3]), f[5], f[6]);
    if (stoi(f[4]) == 0) {
        if (f.size() < 9) throw invalid_argument("No data about borrower!");
        r->available = false;
        r->borrowerName = f[7];
        r->borrowDate = f[8];
    }
    return r;
}
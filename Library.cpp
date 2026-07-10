#include "Library.h"
#include <iostream>
#include <fstream>
#include <algorithm>

using namespace std;

// reads a line and splits it into the data written between delimiters
vector<string> splitLine(const string& line, char l) {
    vector<string> result;
    string current; // temporary string

    for (char c : line) {
        // when we hit the delimiter we store current in the vector and reset it
        if (c == l) {
            result.push_back(current);
            current.clear();
        }
        else {
            current += c;
        }
    }
    result.push_back(current);
    return result;
}

bool isSame(const string& whole, const string& letter) {
    auto it = search(whole.begin(), whole.end(), letter.begin(), letter.end(), [](char a, char b) {
        return tolower(a) == tolower(b);
        });
    return it != whole.end();
}

// we want to save all library items to file using polymorphism.
// we use map so no duplicate IDs are allowed, and unique_ptr automatically
// deletes objects when the map is destroyed
void saveToFile(const map<int, unique_ptr<LibraryItem>>& items, const string& filename) {
    ofstream fout(filename);

    if (!fout) {
        cout << "can't open file!" << endl;
        return;
    }

    // id is the key, item is a pointer to the object
    for (const auto& [id, item] : items) {
        item->saveToFile(fout);
    }

    cout << items.size() << " items saved to " << filename << "\n";
}

void loadFromFile(map<int, unique_ptr<LibraryItem>>& items, const string& filename) {
    ifstream fin(filename);

    if (!fin) {
        cout << "can't open file!" << endl;
        return;
    }

    int loaded = 0, skipped = 0; // counts loaded items and items that couldn't be loaded
    string line;                 // stores one line at a time
    int lineNum = 0;             // shows which line caused an error

    // reads each line in turn and skips empty ones
    while (getline(fin, line)) {
        lineNum++;
        if (line.empty()) continue;

        // if anything goes wrong while processing the line, control jumps to catch
        try {
            vector<string> fields = splitLine(line, '|');
            // a valid line must have at least a type and one data field
            if (fields.size() < 2)
                throw invalid_argument("Too few fields!");

            string type = fields[0]; // type is the first field in each line
            // the rest of the fields (everything but the type) is the data
            vector<string> data(fields.begin() + 1, fields.end());

            // smart pointer that will point at whichever concrete type we create
            unique_ptr<LibraryItem> item;

            if (type == "Book")
                item = Book::fromFileLine(data);
            else if (type == "Magazine")
                item = Magazine::fromFileLine(data);
            else if (type == "DVD")
                item = DVD::fromFileLine(data);
            else if (type == "ResearchPaper")
                item = ResearchPaper::fromFileLine(data);
            else
                throw invalid_argument("Unknown type!");

            int id = item->getId();

            // map automatically prevents duplicates, but we still want to
            // report it as a skipped line rather than silently overwrite
            if (items.contains(id)) {
                throw runtime_error("Duplicate ID!");
            }

            // move because unique_ptr can't be copied
            items[id] = move(item);
            loaded++;

        }
        // catch runs only if something went wrong inside try
        catch (const exception& ex) {
            cout << "Line " << lineNum << " was skipped!" << endl;
            skipped++;
        }
    }

    cout << "Load was completed: " << loaded << " loaded and " << skipped << " skipped" << endl;
}

void addItem(map<int, unique_ptr<LibraryItem>>& items) {
    // ask user which type of object they want to create
    cout << "Add New Item:" << endl;
    cout << "\n 1. Book\n 2. Magazine\n 3. DVD\n 4. Research Paper" << endl;
    cout << "Choice: ";

    int typeChoice;

    if (!(cin >> typeChoice) || typeChoice < 1 || typeChoice > 4) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid type!" << endl;
        return;
    }
    cin.ignore(10000, '\n');

    // checks that the user enters a positive integer
    int id = readPositiveInt(" Enter unique ID: ");

    if (items.contains(id)) {
        cout << "ID already exists!" << endl;
        return;
    }

    unique_ptr<LibraryItem> item;

    switch (typeChoice) {
    case 1:
        item = Book::createFromInput(id);
        break;

    case 2:
        item = Magazine::createFromInput(id);
        break;

    case 3:
        item = DVD::createFromInput(id);
        break;

    case 4:
        item = ResearchPaper::createFromInput(id);
        break;
    }

    // transfers ownership of the unique_ptr to the map; item becomes empty
    items[id] = move(item);

    cout << "Item added!" << endl;
}

void displayAll(const map<int, unique_ptr<LibraryItem>>& items) {
    if (items.empty()) {
        cout << "Library is empty" << endl;
        return;
    }

    cout << "All Items:" << endl;

    for (const auto& [id, item] : items) {
        item->display(cout);
        cout << endl;
    }
}

void searchItems(const map<int, unique_ptr<LibraryItem>>& items) {
    cout << "Search:" << endl;
    cout << " 1. By ID \n 2. By title keyword \n 3. By creator\n 4. By year\n 5. By type" << endl;
    cout << "Choice: ";

    int choice;

    if (!(cin >> choice)) {
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }
    cin.ignore(10000, '\n');

    bool found = false;

    // searches by id in the map and displays
    if (choice == 1) {
        int id = readPositiveInt("Enter ID: ");
        auto it = items.find(id);

        if (it != items.end()) {
            it->second->display(cout);
            found = true;
        }
    }

    // searches by title and displays matches
    else if (choice == 2) {
        string k = readNonEmpty("Enter title keyword: ");

        for (const auto& [id, item] : items) {
            if (isSame(item->getTitle(), k)) {
                item->display(cout);
                found = true;
            }
        }
    }

    // searches by creator and displays matches
    else if (choice == 3) {
        string k = readNonEmpty("Enter creator name: ");

        for (const auto& [id, item] : items) {
            if (isSame(item->getCreator(), k)) {
                item->display(cout);
                found = true;
            }
        }
    }

    // searches by year and displays matches
    else if (choice == 4) {
        int y = readYear("Enter year: ");

        for (const auto& [id, item] : items) {
            if (item->getYear() == y) {
                item->display(cout);
                found = true;
            }
        }
    }

    // searches by type and displays matches
    else if (choice == 5) {
        string type = readNonEmpty("Enter type: ");

        for (const auto& [id, item] : items) {
            if (isSame(item->getType(), type)) {
                item->display(cout);
                found = true;
            }
        }
    }

    if (!found) {
        cout << "No results found" << endl;
    }
}

void borrowItem(map<int, unique_ptr<LibraryItem>>& items) {
    if (items.empty()) {
        cout << "Library is empty!" << endl;
        return;
    }

    int id = readPositiveInt("Enter item ID to borrow it: ");
    auto it = items.find(id);

    if (it == items.end()) {
        cout << "can't find item" << endl;
        return;
    }

    try {
        string name = readNonEmpty("Enter borrower name: ");

        it->second->borrowItem(name, todayString());

        cout << it->second->getTitle() << " is borrowed by " << name << endl;

    }
    catch (const exception& ex) {
        cout << "error!" << endl;
    }
}

void returnItem(map<int, unique_ptr<LibraryItem>>& items) {
    if (items.empty()) {
        cout << "Library is empty" << endl;
        return;
    }

    int id = readPositiveInt("Enter item ID to return: ");
    auto it = items.find(id);

    if (it == items.end()) {
        cout << "Item not found" << endl;
        return;
    }

    try {
        cout << "Overdue days: ";

        int days;

        if (!(cin >> days) || days < 0) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "invalid input" << endl;
            return;
        }

        cin.ignore(10000, '\n');

        // after reading overdue days we mark the item as returned
        double fee = it->second->lateFee(days);
        it->second->returnItem();

        cout << it->second->getTitle() << " is returned" << endl;

        if (days > 0)
            cout << "Late fee: " << fee << " GEL" << endl;
        else
            cout << "No late fee" << endl;

    }
    catch (const exception& ex) {
        cout << "Error" << endl;
    }
}

void deleteItem(map<int, unique_ptr<LibraryItem>>& items) {
    if (items.empty()) {
        cout << "Library is empty" << endl;
        return;
    }

    cout << "Delete by:\n 1. ID\n 2. Index (from 1 to " << items.size() << ")\n Choice: ";
    int choice;

    if (!(cin >> choice)) {
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    cin.ignore(10000, '\n');

    // deleting by id
    if (choice == 1) {
        int id = readPositiveInt("Enter ID: ");
        auto it = items.find(id);

        if (it == items.end()) {
            cout << "can't find item" << endl;
            return;
        }

        cout << it->second->getTitle() << " was deleted" << endl;
        items.erase(it);
    }

    // delete by index
    else if (choice == 2) {
        int in = readPositiveInt("Enter index: ");

        if (in < 1 || in >(int)items.size()) {
            cout << "Invalid index!" << endl;
            return;
        }

        // map is not random access, so we must iterate to the index
        auto it = items.begin();
        int currentIndex = 1;

        while (it != items.end() && currentIndex < in) {
            ++it;
            ++currentIndex;
        }

        cout << it->second->getTitle() << " was deleted" << endl;
        items.erase(it);
    }

    else {
        cout << "Invalid choice" << endl;
    }
}

void sortItems(const map<int, unique_ptr<LibraryItem>>& items) {
    if (items.empty()) {
        cout << "Library is empty" << endl;
        return;
    }

    cout << "Sort By: " << endl;
    cout << "1. Title (from A to Z)\n"
        << " 2. Year (from oldest to newest)\n"
        << "3. Type\n"
        << "4. Availability\n"
        << "Choice: ";

    int choice;

    if (!(cin >> choice)) {
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    cin.ignore(10000, '\n');

    // copy raw pointers into a vector so we can sort without moving ownership
    vector<const LibraryItem*> list;

    for (const auto& [id, item] : items) {
        list.push_back(item.get());
    }

    switch (choice) {
    case 1:
        sort(list.begin(), list.end(), [](const LibraryItem* a, const LibraryItem* b) {
            string ta = a->getTitle();
            string tb = b->getTitle();

            transform(ta.begin(), ta.end(), ta.begin(), ::tolower);
            transform(tb.begin(), tb.end(), tb.begin(), ::tolower);

            return ta < tb;
            });
        break;

    case 2:
        sort(list.begin(), list.end(), [](const LibraryItem* a, const LibraryItem* b) {
            return *a < *b;
            });
        break;

    case 3:
        sort(list.begin(), list.end(), [](const LibraryItem* a, const LibraryItem* b) {
            return a->getType() < b->getType();
            });
        break;

    case 4:
        sort(list.begin(), list.end(), [](const LibraryItem* a, const LibraryItem* b) {
            return a->isAvailable() > b->isAvailable();
            });
        break;

    default:
        cout << "Invalid choice" << endl;
        return;
    }

    cout << "Sorted result:" << endl;

    for (const auto& item : list) {
        item->display(cout);
    }
}

// builds the report and writes it to whichever stream is passed in.
// generateReport() passes cout, exportReport() passes a file stream -
// this way the stats logic only has to be written once.
void printReport(const map<int, unique_ptr<LibraryItem>>& items, ostream& out) {
    out << "\n---Library Report---\n";

    if (items.empty()) {
        out << "No items" << endl;
        return;
    }

    int total = items.size();

    int available = count_if(items.begin(), items.end(), [](const auto& pair) {
        return pair.second->isAvailable();
        });

    int borrowed = total - available;

    int books = count_if(items.begin(), items.end(), [](const auto& pair) {
        return pair.second->getType() == "Book";
        });

    int mags = count_if(items.begin(), items.end(), [](const auto& pair) {
        return pair.second->getType() == "Magazine";
        });

    int dvds = count_if(items.begin(), items.end(), [](const auto& pair) {
        return pair.second->getType() == "DVD";
        });

    int papers = count_if(items.begin(), items.end(), [](const auto& pair) {
        return pair.second->getType() == "ResearchPaper";
        });

    auto minIt = min_element(items.begin(), items.end(), [](const auto& a, const auto& b) {
        return a.second->getYear() < b.second->getYear();
        });

    auto maxIt = max_element(items.begin(), items.end(), [](const auto& a, const auto& b) {
        return a.second->getYear() < b.second->getYear();
        });

    out << "Total items      : " << total << "\n"
        << "Available        : " << available << "\n"
        << "Borrowed         : " << borrowed << "\n"
        << "Books            : " << books << "\n"
        << "Magazines        : " << mags << "\n"
        << "DVDs             : " << dvds << "\n"
        << "Research Papers  : " << papers << "\n"
        << "Oldest item      : " << minIt->second->getTitle()
        << " (" << minIt->second->getYear() << ")\n"
        << "Newest item      : " << maxIt->second->getTitle()
        << " (" << maxIt->second->getYear() << ")" << endl;
}

void generateReport(const map<int, unique_ptr<LibraryItem>>& items) {
    printReport(items, cout);
}

void exportReport(const map<int, unique_ptr<LibraryItem>>& items) {
    ofstream fout("library_report.txt");

    if (!fout) {
        cout << "Can't open file" << endl;
        return;
    }

    printReport(items, fout);
    fout.close();

    cout << "Report is saved to library_report.txt" << endl;
}

void displayMenu() {
    cout << "\n---Library Management System---\n";
    cout << "1. Add a new item\n"
        << "2. Display all items\n"
        << "3. Search items\n"
        << "4. Borrow an item\n"
        << "5. Return an item\n"
        << "6. Delete an item\n"
        << "7. Sort items\n"
        << "8. Generate report\n"
        << "9. Save to file\n"
        << "10. Load from file\n"
        << "11. Export report to file\n"
        << "0. Exit\n"
        << "Choice: ";
}
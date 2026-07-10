#include "Library.h"
#include <iostream>
#include <fstream>

using namespace std;

int main() {
    map<int, unique_ptr<LibraryItem>> items;
    const string DataFile = "library_data.txt";

    ifstream fin(DataFile);
    if (fin) {
        fin.close();
        cout << "File is loading" << endl;
        loadFromFile(items, DataFile);
    }

    int choice;

    do {
        displayMenu();

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Enter a number: " << endl;
            choice = -1;
            continue;
        }

        cin.ignore(10000, '\n');

        switch (choice) {
        case 1: addItem(items); break;
        case 2: displayAll(items); break;
        case 3: searchItems(items); break;
        case 4: borrowItem(items); break;
        case 5: returnItem(items); break;
        case 6: deleteItem(items); break;
        case 7: sortItems(items); break;
        case 8: generateReport(items); break;
        case 9: saveToFile(items, DataFile); break;
        case 10: loadFromFile(items, DataFile); break;
        case 11: exportReport(items); break;

        case 0:
            saveToFile(items, DataFile);
            cout << "End of the program" << endl;
            break;

        default:
            cout << "Invalid choice" << endl;
        }

    } while (choice != 0);

    items.clear();

    return 0;
}
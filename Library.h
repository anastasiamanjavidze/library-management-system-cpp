#pragma once
#include "Book.h"
#include "Magazine.h"
#include "DVD.h"
#include "ResearchPaper.h"
#include "utils.h"
#include <map>
#include <memory>
#include <string>

// reads a line and splits it on delimiter l
std::vector<std::string> splitLine(const std::string& line, char l);

// case-insensitive substring search
bool isSame(const std::string& whole, const std::string& letter);

// we want to save all library items to file using polymorphism.
// we use map so no duplicate IDs are allowed, and unique_ptr automatically
// deletes objects when the map is destroyed
void saveToFile(const std::map<int, std::unique_ptr<LibraryItem>>& items, const std::string& filename);

void loadFromFile(std::map<int, std::unique_ptr<LibraryItem>>& items, const std::string& filename);

void addItem(std::map<int, std::unique_ptr<LibraryItem>>& items);

void displayAll(const std::map<int, std::unique_ptr<LibraryItem>>& items);

void searchItems(const std::map<int, std::unique_ptr<LibraryItem>>& items);

void borrowItem(std::map<int, std::unique_ptr<LibraryItem>>& items);

void returnItem(std::map<int, std::unique_ptr<LibraryItem>>& items);

void deleteItem(std::map<int, std::unique_ptr<LibraryItem>>& items);

void sortItems(const std::map<int, std::unique_ptr<LibraryItem>>& items);

// shared by generateReport and exportReport so the report-building logic
// only has to live in one place
void printReport(const std::map<int, std::unique_ptr<LibraryItem>>& items, std::ostream& out);

void generateReport(const std::map<int, std::unique_ptr<LibraryItem>>& items);

void exportReport(const std::map<int, std::unique_ptr<LibraryItem>>& items);

void displayMenu();

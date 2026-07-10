#pragma once
#include "LibraryItem.h"
#include "utils.h"
#include <vector>
#include <memory>

// derived class from LibraryItem
class Book : public LibraryItem {
private:
    int pages;
    std::string genre;

public:
    // default constructor
    Book();
    // parameterized constructor
    Book(int id, const std::string& title, const std::string& author, int year, int pages, const std::string& genre);

    // destructor
    ~Book() override;

    // getters
    std::string getType() const override;
    double lateFee(int days) const override;
    void display(std::ostream& out) const override;

    // converts data to the correct file format
    void saveToFile(std::ofstream& out) const override;

    // creates object from user input
    static std::unique_ptr<LibraryItem> createFromInput(int id);

    // we use unique_ptr to manage dynamic memory better: it prevents memory leaks
    // and automatically destroys the object once it goes out of scope
    static std::unique_ptr<LibraryItem> fromFileLine(const std::vector<std::string>& f);
};

#pragma once
#include <iostream>
#include <fstream>
#include <string>

class LibraryItem {
protected:
    int id;
    std::string title;
    std::string creator;
    int year;
    bool available;

    // only used when item is borrowed
    std::string borrowerName;
    std::string borrowDate;

public:
    // default constructor
    LibraryItem();

    // parameterized constructor
    LibraryItem(int id, const std::string& title, const std::string& creator, int year);

    // destructor
    virtual ~LibraryItem() {}

    virtual void display(std::ostream& out) const = 0;
    virtual std::string getType() const = 0;
    virtual double lateFee(int days) const = 0;
    virtual void saveToFile(std::ofstream& out) const = 0;

    // getters
    int getId() const;
    std::string getTitle() const;
    std::string getCreator() const;
    int getYear() const;
    bool isAvailable() const;
    std::string getBorrower() const;
    std::string getBorrowDate() const;

    void borrowItem(const std::string& name, const std::string& date);
    void returnItem();

    // operator overloading
    bool operator<(const LibraryItem& other) const;
    bool operator==(const LibraryItem& other) const;

    void printBase(std::ostream& out) const;
};

std::ostream& operator<<(std::ostream& out, const LibraryItem& item);
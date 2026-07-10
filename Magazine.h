#pragma once
#include "LibraryItem.h"
#include "utils.h"
#include <vector>
#include <memory>

class Magazine : public LibraryItem {
private:
    int issueNumber;
    std::string month;

public:
    Magazine();
    Magazine(int id, const std::string& title, const std::string& publisher, int year, int issue, const std::string& month);

    ~Magazine() override;

    std::string getType() const override;
    double lateFee(int days) const override;
    void display(std::ostream& out) const override;

    // converts data to the correct file format
    void saveToFile(std::ofstream& out) const override;

    // creates object from user input
    static std::unique_ptr<LibraryItem> createFromInput(int id);

    // converts file lines into Magazine objects
    static std::unique_ptr<LibraryItem> fromFileLine(const std::vector<std::string>& f);
};

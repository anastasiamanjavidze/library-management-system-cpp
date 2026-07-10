#pragma once
#include "LibraryItem.h"
#include "utils.h"
#include <vector>
#include <memory>

class DVD : public LibraryItem {
private:
    int duration;
    std::string ageRating;

public:
    DVD();
    DVD(int id, const std::string& title, const std::string& director, int year, int duration, const std::string& ageRating);

    ~DVD() override;

    std::string getType() const override;
    double lateFee(int days) const override;
    void display(std::ostream& out) const override;

    // converts data to the correct file format
    void saveToFile(std::ofstream& out) const override;

    // creates object from user input
    static std::unique_ptr<LibraryItem> createFromInput(int id);

    // converts file lines into DVD objects
    static std::unique_ptr<LibraryItem> fromFileLine(const std::vector<std::string>& f);
};
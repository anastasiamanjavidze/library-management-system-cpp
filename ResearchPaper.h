#pragma once
#include "LibraryItem.h"
#include "utils.h"
#include <vector>
#include <memory>

class ResearchPaper : public LibraryItem {
private:
    std::string journal;
    std::string doi;

public:
    ResearchPaper();
    ResearchPaper(int id, const std::string& title, const std::string& author, int year, const std::string& journal, const std::string& doi);

    ~ResearchPaper() override;

    std::string getType() const override;
    double lateFee(int days) const override;
    void display(std::ostream& out) const override;

    // converts data to the correct file format
    void saveToFile(std::ofstream& out) const override;

    // creates object from user input
    static std::unique_ptr<LibraryItem> createFromInput(int id);

    // converts file lines into ResearchPaper objects
    static std::unique_ptr<LibraryItem> fromFileLine(const std::vector<std::string>& f);
};
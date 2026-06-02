#include "Tests.hpp"
#include <iostream>
#include <vector>
#include <string>
#include "Database.hpp"
#include <cstdlib>
#include "Commands.hpp"

std::vector<std::string> parseLine(const std::string& line) {
    std::vector<std::string> sections;
    std::string currentSection = "";
    bool inQuotes = false;

    for (size_t i = 0; i < line.size(); i++) {
        if (line[i] == '"') {
            inQuotes = !inQuotes;
            currentSection += line[i];
        }
        else if (line[i] == ' ' && !inQuotes && currentSection != "") {
            sections.push_back(currentSection);
            currentSection = "";
        }
        else {
            currentSection += line[i];
        }
    }
    if (currentSection != "") {
        sections.push_back(currentSection);
    }
    return sections;
}


int main() {
    //Tests::cellTests();
    //Tests::tableTests();
    //Tests::fileTests();
    //Tests::databaseTests();
    Database db("catalogue.txt");
    
    while (true) {
        std::cout << ">> ";
        std::string line;
        std::getline(std::cin, line);

        std::vector<std::string> sections = parseLine(line);
        if (sections.empty()) continue;

        std::string command = sections[0];

        if (command == "exit") break;
        if (command == "clear") {
            system("cls");
            continue;
        }

        try {
            if (command == "help") {
                Commands::help();
            }
            else if (command == "import") {
                Commands::import(db, sections);
            }
            else if (command == "showtables") {
                Commands::showtables(db);
            }
            else if (command == "describe") {
                Commands::describe(db, sections);
            }
            else if (command == "print") {
                Commands::print(db, sections);
            }
            else if (command == "export") {
                Commands::exportTable(db, sections);
            }
            else if (command == "select") {
                Commands::select(db, sections);
            }
            else if (command == "addcolumn") {
                Commands::addColumn(db, sections);
            }
            else if (command == "update") {
                Commands::update(db, sections);
            }
            else if (command == "delete") {
                Commands::deleteRows(db, sections);
            }
            else if (command == "insert") {
                Commands::insert(db, sections);
            }
            else if (command == "innerjoin") {
                Commands::innerJoin(db, sections);
            }
            else if (command == "rename") {
                Commands::rename(db, sections);
            }
            else if (command == "count") {
                Commands::count(db, sections);
            }
            else if (command == "aggregate") {
                Commands::aggregate(db, sections);
            }
            else {
                std::cout << "No such command exists! Use \"help\" for more info!\n";
            }
        }
        catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }

    return 0;
}
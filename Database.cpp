#include "Database.hpp"
#include <fstream>
#include <stdexcept>
#include <iostream>

Database::Database(const std::string& catalogueFile) {
    this->catalogueFile = catalogueFile;
    loadCatalogue();
}

Database::~Database() {
    for (size_t i = 0; i < tables.size(); i++) {
        delete tables[i];
    }
    tables.clear();
}

Table* Database::getTable(const std::string& tableName) {
    for (size_t i = 0; i < tables.size(); i++) {
        if (tables[i]->getName() == tableName) {
            return tables[i];
        }
    }
    return nullptr;
}

bool Database::isTableInCatalogue(const std::string& tableName) const {
    for (size_t i = 0; i < catalogue.size(); i++) {
        if (catalogue[i].tableName == tableName) {
            return true;
        }
    }
    return false;
}

void Database::loadCatalogue() {
    std::ifstream input(catalogueFile);

    if (input.is_open()) {
        std::string line;
        std::string tableName, tableFile;
        while (std::getline(input, line)) {
            tableName = "";
            tableFile = "";
            bool atName = true;
            for (size_t i = 0; i < line.length(); i++) {
                if (line[i] == '|') {
                    atName = false;
                }else if (atName) {
                    tableName += line[i];
                }
                else {
                    tableFile += line[i];
                }
            }
            catalogue.push_back(CatalogueCell{ tableName, tableFile });
        }

        input.close();
    }
    else {
        std::ofstream create(catalogueFile);
        create.close();
    }
}

void Database::saveCatalogue() const{
    std::ofstream output(catalogueFile);
    if (output.is_open()) {
        for (size_t i = 0; i < catalogue.size(); i++) {
            output << catalogue[i].tableName << "|" << catalogue[i].tableFile << "\n";
        }
        output.close();
    }
    else {
        throw std::invalid_argument("Couldn't open catalogue file!");
    }
}

void Database::showTables() const {
    if (catalogue.size() == 0) {
        std::cout << "No tables yet!\n";
        return;
    }
    for (size_t i = 0; i < catalogue.size(); i++) {
        std::cout << catalogue[i].tableName << "\n";
    }
}

void Database::loadTable(const std::string& tableName) {
    if (getTable(tableName) != nullptr) return;

    for (size_t i = 0; i < catalogue.size(); i++) {
        if (catalogue[i].tableName == tableName) {
            Table* newTable = new Table();
            try {
                newTable->loadFromFile(catalogue[i].tableFile);
                tables.push_back(newTable);
            }
            catch (const std::invalid_argument& e) {
                delete newTable;
                throw e;
            }
            return;
        }
    }
    throw std::invalid_argument("Table not in catalogue!");
}

void Database::importTable(const std::string& filename) {
    std::ifstream input(filename);
    if (!input.is_open()) {
        throw std::invalid_argument("Cannot open file!");
    }

    std::string name;
    std::getline(input, name);
    input.close();

    if (isTableInCatalogue(name) == false) {
        Table* newTable = new Table();
        try {
            newTable->loadFromFile(filename);
            tables.push_back(newTable);

            catalogue.push_back(CatalogueCell{ name, filename });
            saveCatalogue();
        }
        catch (const std::invalid_argument& e) {
            delete newTable;
            throw e;
        }
    }
    else {
        throw std::invalid_argument("Table already exists!");
    }
}

void Database::exportTable(const std::string& tableName, const std::string& filename) {
    if (isTableInCatalogue(tableName) == false) {
        throw std::invalid_argument("Table not in catalogue!");
    }
    loadTable(tableName);
    Table* table = getTable(tableName);
    if (table == nullptr) {
        throw std::invalid_argument("Table \"" + tableName + "\" does not exist!");
    }

    table->saveToFile(filename);
}

void Database::rename(const std::string& oldName, const std::string& newName) {
    if (newName == oldName) return;
    if (isTableInCatalogue(oldName) == false) {
        throw std::invalid_argument("Table not in catalogue!");
    }
    if (isTableInCatalogue(newName) == true) {
        throw std::invalid_argument("Table with that name already exists!");
    }
    loadTable(oldName);

    Table* table = getTable(oldName);
    if (table == nullptr) {
        throw std::invalid_argument("Table \"" + oldName + "\" does not exist!");
    }

    table->setName(newName);
    for (size_t i = 0; i < catalogue.size(); i++) {
        if (catalogue[i].tableName == oldName) {
            catalogue[i].tableName = newName;
            saveCatalogue();
            table->saveToFile(catalogue[i].tableFile);
            break;
        }
    }
}

void Database::innerJoin(size_t column1, size_t column2, const std::string& table1Name, const std::string& table2Name) {
    if (isTableInCatalogue(table1Name) == false || isTableInCatalogue(table2Name) == false) {
        throw std::invalid_argument("Table not in catalogue!");
    }
    loadTable(table1Name);
    loadTable(table2Name);
    Table* table1 = getTable(table1Name);
    Table* table2 = getTable(table2Name);
    if (table1 == nullptr || table2 == nullptr) {
        throw std::invalid_argument("Table does not exist!");
    }

    table1->innerJoinWith(table2, column1, column2);
}
#pragma once
#include <vector>
#include <string>
#include "Table.hpp"

struct CatalogueCell {
    std::string tableName;
    std::string tableFile;
};

class Database {
private:
    std::vector<Table*> tables;
    std::string catalogueFile;
    std::vector<CatalogueCell> catalogue;

public:
    Database(const std::string& catalogueFile);
    ~Database();

    void loadCatalogue();
    void saveCatalogue() const;
    void loadTable(const std::string& tableName);
    Table* getTable(const std::string& tableName);
    bool isTableInCatalogue(const std::string& tableName) const;

    void showTables() const;
    void importTable(const std::string& filename);
    void exportTable(const std::string& tableName, const std::string& filename);
    void rename(const std::string& oldName, const std::string& newName);
    void innerJoin(size_t column1, size_t column2, const std::string& table1, const std::string& table2);
};
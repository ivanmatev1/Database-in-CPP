#pragma once
#include "Database.hpp"
#include <vector>
#include <string>

namespace Commands {
    void help();
    void import(Database& db, const std::vector<std::string>& sections);
    void showtables(const Database& db);
    void describe(Database& db, const std::vector<std::string>& sections);
    void print(Database& db, const std::vector<std::string>& sections);
    void exportTable(Database& db, const std::vector<std::string>& sections);
    void select(Database& db, const std::vector<std::string>& sections);
    void addColumn(Database& db, const std::vector<std::string>& sections);
    void update(Database& db, const std::vector<std::string>& sections);
    void deleteRows(Database& db, const std::vector<std::string>& sections);
    void insert(Database& db, const std::vector<std::string>& sections);
    void innerJoin(Database& db, const std::vector<std::string>& sections);
    void rename(Database& db, const std::vector<std::string>& sections);
    void count(Database& db, const std::vector<std::string>& sections);
    void aggregate(Database& db, const std::vector<std::string>& sections);
}
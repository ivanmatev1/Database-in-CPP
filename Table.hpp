#pragma once
#include "Row.hpp"

struct Column {
    std::string name;
    CellType type;
};

enum class AggregateOperations {
    Sum,
    Product,
    Max,
    Min
};

class Table {
private:
    std::string tableName;
    std::vector<Column> schema;
    std::vector<Row> rows;

    void parseSchemaLine(const std::string& line);
    void parseDataLine(const std::string& line);
public:
    Table() = default;
    Table(const std::string& name);

    bool insertRow(const Row& newRow);
    size_t updateRows(size_t searchColumn, const std::string& searchValue, size_t targetColumn, const std::string& newValue);
    size_t deleteRows(size_t searchColumn, const std::string& searchValue);
    void print() const;
    void printPaginated(size_t numOfRows) const;
    bool addColumn(const std::string& name, CellType type);
    std::string getName() const;
    void setName(const std::string& name);
    void describe() const;
    void select(size_t searchColumn, const std::string& searchValue) const;
    size_t count(size_t searchColumn, const std::string& searchValue) const;
    double aggregate(size_t searchColumn, const std::string& searchValue, size_t targetColumn, AggregateOperations operation) const;
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
    void innerJoinWith(Table* otherTable, size_t myCol, size_t otherCol) const;
};
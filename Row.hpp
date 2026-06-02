#pragma once
#include <vector>
#include "Cell.hpp"

class Row {
private:
    std::vector<Cell*> cells;
    void copyFrom(const Row& other);
    void freeMemory();

public:
    Row() = default;
    ~Row();
    Row(const Row& other);
    Row& operator=(const Row& other);

    void addCell(Cell* cell);
    size_t getSize() const;
    const Cell* getCell(size_t index) const;
    void print() const;
    void setCell(size_t index, Cell* newCell);
    std::string toString() const;
};
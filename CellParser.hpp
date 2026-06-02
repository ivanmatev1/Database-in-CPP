#pragma once
#include "Cell.hpp"

namespace CellParser {
    Cell* createCell(const std::string& input);
    bool compareCells(const Cell* cell1, const Cell* cell2);
    std::string typeToString(CellType type);
    CellType stringToType(const std::string& string);
}
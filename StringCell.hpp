#pragma once
#include "Cell.hpp"

class StringCell : public Cell {
private:
	std::string value;
public:
	StringCell(const std::string& value);
	void print() const override;
	std::string toString() const override;
	CellType getType() const override;
	Cell* clone() const override;
};
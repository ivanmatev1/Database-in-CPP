#pragma once
#include "Cell.hpp"

class NullCell : public Cell {
public:
	void print() const override;
	std::string toString() const override;
	CellType getType() const override;
	Cell* clone() const override;
};
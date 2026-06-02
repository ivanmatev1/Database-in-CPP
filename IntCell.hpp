#pragma once
#include "Cell.hpp"

class IntCell : public Cell {
private:
	int value;
public:
	IntCell(int value);
	void print() const override;
	std::string toString() const override;
	CellType getType() const override;
	Cell* clone() const override;
	double getNumericValue() const override;
};
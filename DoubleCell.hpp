#pragma once
#include "Cell.hpp"

class DoubleCell : public Cell {
private:
	double value;
public:
	DoubleCell(double value);
	void print() const override;
	std::string toString() const override;
	CellType getType() const override;
	Cell* clone() const override;
	double getNumericValue() const override;
};
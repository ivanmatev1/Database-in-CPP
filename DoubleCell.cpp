#include "DoubleCell.hpp"
#include <iostream>

DoubleCell::DoubleCell(double value) : value(value) {}

void DoubleCell::print() const {
	std::cout << value;
}

std::string DoubleCell::toString() const {
	return std::to_string(value);
}

CellType DoubleCell::getType() const {
	return CellType::Double;
}

Cell* DoubleCell::clone() const {
	return new DoubleCell(*this);
}

double DoubleCell::getNumericValue() const {
	return value;
}
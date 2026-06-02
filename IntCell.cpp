#include "IntCell.hpp"
#include <iostream>

IntCell::IntCell(int value) : value(value) {}

void IntCell::print() const{
	std::cout << value;
}

std::string IntCell::toString() const {
	return std::to_string(value);
}

CellType IntCell::getType() const {
	return CellType::Int;
}

Cell* IntCell::clone() const {
	return new IntCell(*this);
}

double IntCell::getNumericValue() const {
	return value;
}
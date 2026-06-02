#include "NullCell.hpp"
#include <iostream>

void NullCell::print() const {
	std::cout << "NULL";
}

std::string NullCell::toString() const {
	return "NULL";
}

CellType NullCell::getType() const {
	return CellType::Null;
}

Cell* NullCell::clone() const {
	return new NullCell(*this);
}
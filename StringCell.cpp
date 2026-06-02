#include "StringCell.hpp"
#include <iostream>

StringCell::StringCell(const std::string& value) : value(value) {}

void StringCell::print() const {
	std::cout << value;
}

std::string StringCell::toString() const {
	return value; // return "\"" + value + "\"";
}

CellType StringCell::getType() const {
	return CellType::String;
}

Cell* StringCell::clone() const {
	return new StringCell(*this);
}
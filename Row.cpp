#include "Row.hpp"
#include <vector>
#include <iostream>
#include <stdexcept>

size_t Row::getSize() const {
	return cells.size();
}

void Row::print() const {
	std::cout << "| ";
	for (size_t i = 0; i < cells.size(); i++) {
		cells[i]->print();
		std::cout << " | ";
	}
	std::cout << "\n";
}

std::string Row::toString() const {
	std::string str = "";
	for (size_t i = 0; i < cells.size(); i++) {
		str += "|";
		if (cells[i]->getType() == CellType::String) {
			str += "\"" + cells[i]->toString() + "\"";
		}
		else {
			str += cells[i]->toString();
		}
	}
	str += "\n";
	return str;
}

const Cell* Row::getCell(size_t index) const {
	if (index >= cells.size()) {
		throw std::invalid_argument("Index out of range!");
	}
	return cells[index];
}

void Row::addCell(Cell* cell) {
	cells.push_back(cell);
}

void Row::freeMemory() {
	for (size_t i = 0; i < cells.size(); i++) {
		delete cells[i];
	}
	cells.clear();
}

Row::~Row() {
	freeMemory();
}

void Row::copyFrom(const Row& other) {
	for (size_t i = 0; i < other.getSize(); i++) {
		cells.push_back(other.cells[i]->clone());
	}
}

Row::Row(const Row& other) {
	copyFrom(other);
}

Row& Row::operator=(const Row& other) {
	if (this != &other) {
		freeMemory();
		copyFrom(other);
	}
	return *this;
}

void Row::setCell(size_t index, Cell* newCell) {
	if (index >= cells.size()) {
		throw std::invalid_argument("Index out of range!");
	}
	delete cells[index];
	cells[index] = newCell;
}
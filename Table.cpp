#include "Table.hpp"
#include "CellParser.hpp"
#include <iostream>
#include <fstream>
#include <stdexcept>

Table::Table(const std::string& name): tableName(name){}

std::string Table::getName() const {
	return tableName;
}

bool Table::insertRow(const Row& newRow) {
	if (newRow.getSize() != schema.size())
		return false;

	for (size_t i = 0; i < newRow.getSize(); i++) {
		CellType currCellType = newRow.getCell(i)->getType();
		if (currCellType != CellType::Null && currCellType != schema[i].type)
			return false;
	}

	rows.push_back(newRow);
	return true;
}

bool Table::addColumn(const std::string& name, CellType type) {
	for (size_t i = 0; i < schema.size(); i++) {
		if (name == schema[i].name) return false;
	}

	schema.push_back(Column{name, type});

	for (size_t i = 0; i < rows.size(); i++) {
		rows[i].addCell(CellParser::createCell("NULL"));
	}

	return true;
}

void Table::print() const {
	std::cout << "| ";
	for (size_t i = 0; i < schema.size(); i++) {
		std::cout << schema[i].name << " | ";
	}
	std::cout << "\n" << "--------------------------------------------" << "\n";

	for (size_t i = 0; i < rows.size(); i++) {
		rows[i].print();
	}
}

size_t Table::deleteRows(size_t searchColumn, const std::string& searchValue) {
	if (searchColumn >= schema.size()) return 0;

	Cell* searchCell = nullptr;
	try {
		searchCell = CellParser::createCell(searchValue);
	} catch (const std::invalid_argument&) {
		return 0;
	}
	std::vector<Row> newRows;
	size_t count = 0;

	for (size_t i = 0; i < rows.size(); i++) {
		if (CellParser::compareCells(rows[i].getCell(searchColumn), searchCell)){
			count++;
		}
		else {
			newRows.push_back(rows[i]);
		}
	}
	delete searchCell;
	rows = newRows;
	return count;
}

size_t Table::updateRows(size_t searchColumn, const std::string& searchValue, size_t targetColumn, const std::string& newValue) {
	if (searchColumn >= schema.size() || targetColumn >= schema.size()) return 0;

	
	Cell* searchCell = nullptr;
	Cell* newCell = nullptr;

	try {
		searchCell = CellParser::createCell(searchValue);
		newCell = CellParser::createCell(newValue);
	}
	catch (const std::invalid_argument&) {
		delete searchCell;
		return 0;
	}

	if (newCell->getType() != schema[targetColumn].type && newCell->getType() != CellType::Null) {
		delete searchCell;
		delete newCell;
		return 0;
	}
	size_t count = 0;

	for (size_t i = 0; i < rows.size(); i++) {
		if (CellParser::compareCells(rows[i].getCell(searchColumn), searchCell)) {
			rows[i].setCell(targetColumn, newCell->clone());
			count++;
		}
	}
	delete newCell;
	delete searchCell;
	return count;
}

void Table::describe() const {
	for (size_t i = 0; i < schema.size(); i++) {
		std::cout << schema[i].name << ":" << CellParser::typeToString(schema[i].type) << "|null\n";
	}
}

//stranizirane trqbva
void Table::select(size_t searchColumn, const std::string& searchValue) const {
	if (searchColumn >= schema.size()) return;

	Cell* searchCell = nullptr;
	try {
		searchCell = CellParser::createCell(searchValue);
	}
	catch (const std::invalid_argument&) {
		return;
	}
	bool hasFound = false;
	for (size_t i = 0; i < rows.size(); i++) {
		if (CellParser::compareCells(rows[i].getCell(searchColumn), searchCell)) {
			rows[i].print();
			hasFound = true;
		}
	}
	if (hasFound == false) {
		std::cout << "No matches were found!\n";
	}
	delete searchCell;
}

size_t Table::count(size_t searchColumn, const std::string& searchValue) const {
	if (searchColumn >= schema.size()) return 0;

	Cell* searchCell = nullptr;
	try {
		searchCell = CellParser::createCell(searchValue);
	}
	catch (const std::invalid_argument&) {
		return 0;
	}
	size_t count = 0;
	for (size_t i = 0; i < rows.size(); i++) {
		if (CellParser::compareCells(rows[i].getCell(searchColumn), searchCell)) {
			count++;
		}
	}
	delete searchCell;
	return count;
}

double Table::aggregate(size_t searchColumn, const std::string& searchValue, size_t targetColumn, AggregateOperations operation) const {
	if (searchColumn >= schema.size() || targetColumn >= schema.size()) {
		throw std::invalid_argument("Index out of range!");
	}
	if (schema[targetColumn].type != CellType::Double && schema[targetColumn].type != CellType::Int) {
		throw std::invalid_argument("Not a numeric column!");
	}
	if (rows.size() == 0) {
		throw std::invalid_argument("No rows yet!");
	}
	double sum = 0;
	double product = 1;
	double max, min;
	bool isFirst = true;

	Cell* searchCell = CellParser::createCell(searchValue); // tuk ne pravq try catch zashtoto taka ili inache se ochakva da se hvyrli greshka pri problem

	for (size_t i = 0; i < rows.size(); i++) {
		if (CellParser::compareCells(rows[i].getCell(searchColumn), searchCell) && rows[i].getCell(targetColumn)->getType() != CellType::Null) {
			double currValue = rows[i].getCell(targetColumn)->getNumericValue();
			sum += currValue;
			product *= currValue;
			if (isFirst) {
				max = currValue;
				min = currValue;
				isFirst = false;
			}
			else {
				max = max > currValue ? max : currValue;
				min = min < currValue ? min : currValue;
			}
		}
	}

	delete searchCell;

	if (isFirst) {
		throw std::invalid_argument("No matches found!");
	}
	switch (operation) {
		case AggregateOperations::Sum: return sum;
		case AggregateOperations::Product: return product;
		case AggregateOperations::Max: return max;
		case AggregateOperations::Min: return min;
	}
}

void Table::saveToFile(const std::string& filename) const {
	std::ofstream output(filename);
	if (output.is_open()) {
		output << tableName << "\n";
		for (size_t i = 0; i < schema.size(); i++) {
			output << "|" << schema[i].name << ":" << CellParser::typeToString(schema[i].type);
		}
		output << "\n";
		for (size_t i = 0; i < rows.size(); i++) {
			output << rows[i].toString();
		}
		output.close();
	}
	else {
		throw std::invalid_argument("Couldn't open file!");
	}
}

void Table::parseSchemaLine(const std::string& line) {
	std::string columnName = "";
	std::string columnType = "";
	bool atName = true;

	for (size_t i = 0; i < line.length(); i++) {
		if (line[i] == '|') {
			if (columnName != "" && columnType != "") {
				CellType type = CellType::Null;
				try {
					type = CellParser::stringToType(columnType);
				}
				catch (const std::invalid_argument&) {
					rows.clear();
					schema.clear();
					throw std::invalid_argument("Invalid type in schema!");
				}
				schema.push_back(Column{ columnName, type });
			}
			atName = true;
			columnName = "";
			columnType = "";
		}
		else if (line[i] == ':') {
			atName = false;
		}
		else if (atName) {
			columnName += line[i];
		}
		else {
			columnType += line[i];
		}
	}

	if (columnName != "" && columnType != "") {
		CellType type = CellType::Null;
		try {
			type = CellParser::stringToType(columnType);
		}
		catch (const std::invalid_argument&) {
			rows.clear();
			schema.clear();
			throw std::invalid_argument("Invalid type in schema!");
		}
		schema.push_back(Column{ columnName, type });
	}

}

std::vector<std::string> splitLine(const std::string& line, char devider) {
	std::vector<std::string> cells;
	std::string currentCell = "";
	bool inQuotes = false;
	bool specialSymbol = false;

	for (size_t i = 0; i < line.size(); i++) {
		if (line[i] == '\\' && !specialSymbol) {
			specialSymbol = true;
			currentCell += line[i];
		}
		else if (line[i] == '"' && !specialSymbol) {
			inQuotes = !inQuotes;
			currentCell += line[i];
			specialSymbol = false;
		}
		else if (line[i] == devider && !inQuotes) {
			cells.push_back(currentCell);
			currentCell = "";
			specialSymbol = false;
		}
		else {
			currentCell += line[i];
			specialSymbol = false;
		}
	}
	cells.push_back(currentCell);
	return cells;
}

void Table::parseDataLine(const std::string& line) {
	std::vector<std::string> stringCells = splitLine(line, '|');
	Row newRow;
	for (size_t i = 1; i < stringCells.size(); i++) { // pochvame s prazen element
		try {
			newRow.addCell(CellParser::createCell(stringCells[i]));
		}
		catch (const std::invalid_argument&) {
			throw std::invalid_argument("Invalid Cell!");
		}
	}
	rows.push_back(newRow);
}

void Table::loadFromFile(const std::string& filename) {
	std::ifstream input(filename);
	std::string line = "";
	if (input.is_open()) {
		rows.clear();
		schema.clear();
		bool isName = true;
		bool isSchema = false;

		while (std::getline(input, line)) {
			if (isName) {
				tableName = line;
				isName = false;
				isSchema = true;
			}else if (isSchema) {
				parseSchemaLine(line);
				isSchema = false;
			} else {
				parseDataLine(line);
			}
		}
	}
	else {
		throw std::invalid_argument("Couldn't open file!");
	}
}

void Table::setName(const std::string& name) {
	tableName = name;
}

void Table::innerJoinWith(Table* otherTable, size_t myCol, size_t otherCol) const {
	if (myCol >= schema.size() || otherCol >= otherTable->schema.size()) {
		throw std::invalid_argument("Index out of range!");
	}
	//prinit schema
	std::cout << schema[myCol].name << " | ";
	for (size_t i = 0; i < schema.size(); i++) {
		if (i == myCol) continue;
		std::cout << schema[i].name << " | ";
	}

	for (size_t i = 0; i < otherTable->schema.size(); i++) {
		if (i == otherCol) continue;
		std::cout << otherTable->schema[i].name << " | ";
	}
	std::cout << "\n";


	for (size_t i = 0; i < rows.size(); i++) {
		if (rows[i].getCell(myCol)->getType() == CellType::Null) continue;

		for (size_t j = 0; j < otherTable->rows.size(); j++) {
			if (rows[i].getCell(myCol)->toString() == otherTable->rows[j].getCell(otherCol)->toString()) {
				//printiraneto rows
				rows[i].getCell(myCol)->print();
				std::cout <<  " | ";
				for (size_t k = 0; k < rows[i].getSize(); k++) {
					if (k == myCol) continue;
					rows[i].getCell(k)->print();
					std::cout << " | ";
				}

				for (size_t k = 0; k < otherTable->rows[j].getSize(); k++) {
					if (k == otherCol) continue;
					otherTable->rows[j].getCell(k)->print();
					std::cout << " | ";
				}

				std::cout << "\n";
			}
		}
	}
}

void Table::printPaginated(size_t pageSize) const {
	if (rows.empty()) {
		std::cout << "Table is empty!\n";
		return;
	}

	size_t currentPage = 0;
	size_t totalPages = (rows.size() + pageSize - 1) / pageSize;
	char command; // n, p , q

	do {
		std::cout << "| ";
		for (size_t i = 0; i < schema.size(); i++) {
			std::cout << schema[i].name << " | ";
		}
		std::cout << "\n" << "============================================" << "\n";

		size_t i = currentPage * pageSize;
		size_t end = (rows.size() < i + pageSize ? rows.size() : i + pageSize);
		for (; i < end; i++) {
			rows[i].print();
		}
		std::cout << "\n" << "--------------------------------------------" << "\n";

		std::cout << currentPage+1 << "/" << totalPages << "  [n]ext, [p]rev [q]uit >> ";
		std::cin >> command;
		if (command == 'q') {
			break;
		}else if (command == 'n') {
			if (currentPage + 1 == totalPages) {
				std::cout << "Already at last page!\n";
				continue;
			}
			currentPage++;
		}
		else if (command == 'p') {
			if (currentPage == 0) {
				std::cout << "Already at first page!\n";
				continue;
			}
			currentPage--;
		}
		else {
			std::cout << "Invalid command!\n";
			continue;
		}
	} while (command != 'q');

}
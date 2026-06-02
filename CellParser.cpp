#include "CellParser.hpp"
#include "NullCell.hpp"
#include "IntCell.hpp"
#include "DoubleCell.hpp"
#include "StringCell.hpp"
#include <stdexcept>

std::string extractString(const std::string& input) {
	std::string result = "";
	for (size_t i = 1; i < input.length() - 1; i++) {
		if (input[i] == '\\'){
			if (i + 1 == input.length() - 1 || (input[i+1] != '\\' && input[i+1] != '"')) {
				throw std::invalid_argument("Invalid String!");
			}
			result += input[++i];
		}
		else if (input[i] == '"') {
			throw std::invalid_argument("Invalid String!");
		}
		else {
			result += input[i];
		}
	}
	return result;
}

bool isValidInteger(const std::string& input) {
	if (input.empty()) 
		return false;

	size_t i = 0;
	if (input.front() == '+' || input.front() == '-') {
		if (input.length() == 1) {
			return false;
		}
		i = 1;
	}

	for (; i < input.length(); i++) {
		if (input[i] < '0' || input[i] > '9') {
			return false;
		}
	}

	return true;
}

bool isValidDouble(const std::string& input) {
	if (input.empty()) return false;

	size_t i = 0;
	if (input.front() == '+' || input.front() == '-') {
		if (input.length() == 1) {
			return false;
		}
		i = 1;
	}
	bool hasDot = false;
	bool hasDigitsBefore = false;
	bool hasDigitsAfter = false;

	for (; i < input.length(); i++) {
		if (input[i] == '.') {
			if (hasDot) return false;
			hasDot = true;
		}
		else if (input[i] >= '0' && input[i] <= '9') {
			if (!hasDot) hasDigitsBefore = true;
			if (hasDot) hasDigitsAfter = true;
		}
		else {
			return false;
		}
	}

	return hasDot && hasDigitsAfter && hasDigitsBefore;
}


Cell* CellParser::createCell(const std::string& input) {
	if (input == "NULL") {
		return new NullCell();
	}
	if (input.length() >= 2 && input.front() == '"' && input.back() == '"') {
		return new StringCell(extractString(input));
	}
	if (isValidDouble(input)) {
		return new DoubleCell(std::stod(input));
	}
	if (isValidInteger(input)) {
		return new IntCell(std::stoi(input));
	}
	throw std::invalid_argument("Invalid type!");
}

bool CellParser::compareCells(const Cell* cell1, const Cell* cell2) {
	return cell1->toString() == cell2->toString() && cell1->getType() == cell2->getType();
}

std::string CellParser::typeToString(CellType type) {
	switch (type) {
	case CellType::Int:	return "int";
	case CellType::Double:	return "double";
	case CellType::String:	return "string";
	case CellType::Null:	return "null";
	default:	return "unknown";
	}
}

CellType CellParser::stringToType(const std::string& string) {
	if (string == "int") return CellType::Int;
	if (string == "double") return CellType::Double;
	if (string == "string") return CellType::String;
	if (string == "null") return CellType::Null;
	throw std::invalid_argument("Invalid cell type!");
}
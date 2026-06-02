#include "Commands.hpp"
#include <iostream>
#include "CellParser.hpp"
#include "Row.hpp"

bool isValidColumn(const std::string& column) {
	if (column.empty()) return false;
	for (size_t i = 0; i < column.size(); i++) {
		if (column[i] < '0' || column[i] > '9') {
			return false;
		}
	}
	return true;
}

void Commands::showtables(const Database& db) {
	db.showTables();
}

void Commands::import(Database& db, const std::vector<std::string>& sections) {
	if (sections.size() != 2) {
		throw std::invalid_argument("Usage: import <file_name>");
	}
	db.importTable(sections[1]);
	std::cout << "Success Import!\n";
}

void Commands::describe(Database& db, const std::vector<std::string>& sections) {
	if (sections.size() != 2) {
		throw std::invalid_argument("Usage: describe <name>");
	}

	db.loadTable(sections[1]);
	Table* table = db.getTable(sections[1]);
	if (table == nullptr) {
		throw std::invalid_argument("Table \"" + sections[1] + "\" does not exist!");
	}

	table->describe();
}

void Commands::print(Database& db, const std::vector<std::string>& sections) {
	if (sections.size() != 2) {
		throw std::invalid_argument("Usage: print <name>");
	}

	db.loadTable(sections[1]);
	Table* table = db.getTable(sections[1]);
	if (table == nullptr) {
		throw std::invalid_argument("Table \"" + sections[1] + "\" does not exist!");
	}

	table->printPaginated(10);
}

void Commands::exportTable(Database& db, const std::vector<std::string>& sections) {
	if (sections.size() != 3) {
		throw std::invalid_argument("Usage: export <name> <file name>");
	}
	db.exportTable(sections[1], sections[2]);	
}

void Commands::select(Database& db, const std::vector<std::string>& sections) {
	if (sections.size() != 4) {
		throw std::invalid_argument("Usage: select <column-n> <value> <table name>");
	}

	if (!isValidColumn(sections[1])) {
		throw std::invalid_argument("Invalid column type!");
	}

	int columnIndex = std::stoi(sections[1]);
	if (columnIndex <= 0) {
		throw std::invalid_argument("Column index must be greater than 0!");
	}

	db.loadTable(sections[3]);
	Table* table = db.getTable(sections[3]);
	if (table == nullptr) {
		throw std::invalid_argument("Table \"" + sections[3] + "\" does not exist!");
	}

	table->select(columnIndex -1, sections[2]);
}

void Commands::addColumn(Database& db, const std::vector<std::string>& sections) {
	if (sections.size() != 4) {
		throw std::invalid_argument("Usage: addcolumn <table name> <column name> <column type>");
	}

	db.loadTable(sections[1]);
	Table* table = db.getTable(sections[1]);
	if (table == nullptr) {
		throw std::invalid_argument("Table \"" + sections[1] + "\" does not exist!");
	}

	table->addColumn(sections[2], CellParser::stringToType(sections[3]));
}

void Commands::update(Database& db, const std::vector<std::string>& sections) {
	if (sections.size() != 6) {
		throw std::invalid_argument("Usage: update <table name> <search column n> <search value> <target column n> <target value>");
	}

	if (!isValidColumn(sections[2]) || !isValidColumn(sections[4])) {
		throw std::invalid_argument("Invalid column type!");
	}

	int columnIndex1 = std::stoi(sections[2]);
	int columnIndex2 = std::stoi(sections[4]);
	if (columnIndex1 <= 0 || columnIndex2 <= 0) {
		throw std::invalid_argument("Column index must be greater than 0!");
	}

	db.loadTable(sections[1]);
	Table* table = db.getTable(sections[1]);
	if (table == nullptr) {
		throw std::invalid_argument("Table \"" + sections[1] + "\" does not exist!");
	}

	table->updateRows(columnIndex1 - 1, sections[3], columnIndex2 - 1, sections[5]);
}

void Commands::deleteRows(Database& db, const std::vector<std::string>& sections) {
	if (sections.size() != 4) {
		throw std::invalid_argument("Usage: delete <table name> <search column n> <search value>");
	}

	if (!isValidColumn(sections[2])) {
		throw std::invalid_argument("Invalid column type!");
	}

	int columnIndex = std::stoi(sections[2]);
	if (columnIndex <= 0) {
		throw std::invalid_argument("Column index must be greater than 0!");
	}

	db.loadTable(sections[1]);
	Table* table = db.getTable(sections[1]);
	if (table == nullptr) {
		throw std::invalid_argument("Table \"" + sections[1] + "\" does not exist!");
	}

	table->deleteRows(columnIndex - 1, sections[3]);
}

void Commands::insert(Database& db, const std::vector<std::string>& sections) {
	if (sections.size() <= 2) {
		throw std::invalid_argument("Usage: insert <table name> <column 1> … <column n>");
	}
	Row newRow;
	for (size_t i = 2; i < sections.size(); i++) {
		newRow.addCell(CellParser::createCell(sections[i]));
	}

	db.loadTable(sections[1]);
	Table* table = db.getTable(sections[1]);
	if (table == nullptr) {
		throw std::invalid_argument("Table \"" + sections[1] + "\" does not exist!");
	}

	if (!table->insertRow(newRow)) {
		throw std::invalid_argument("Insert failed!");
	}
}

void Commands::innerJoin(Database& db, const std::vector<std::string>& sections) {
	if (sections.size() != 5) {
		throw std::invalid_argument("Usage: innerjoin <table 1> <column n1> <table 2> <column n2>");
	}

	if (!isValidColumn(sections[2]) || !isValidColumn(sections[4])) {
		throw std::invalid_argument("Invalid column type!");
	}

	int columnIndex1 = std::stoi(sections[2]);
	int columnIndex2 = std::stoi(sections[4]);
	if (columnIndex1 <= 0 || columnIndex2 <= 0) {
		throw std::invalid_argument("Column index must be greater than 0!");
	}

	db.innerJoin(columnIndex1 - 1, columnIndex2 - 1, sections[1], sections[3]);
}

void Commands::rename(Database& db, const std::vector<std::string>& sections) {
	if (sections.size() != 3) {
		throw std::invalid_argument("Usage: rename <old name> <new name>");
	}

	db.rename(sections[1], sections[2]);
}

void Commands::count(Database& db, const std::vector<std::string>& sections) {
	if (sections.size() != 4) {
		throw std::invalid_argument("Usage: count <table name> <search column n> <search value>");
	}

	if (!isValidColumn(sections[2])) {
		throw std::invalid_argument("Invalid column type!");
	}

	int columnIndex = std::stoi(sections[2]);
	if (columnIndex <= 0) {
		throw std::invalid_argument("Column index must be greater than 0!");
	}

	db.loadTable(sections[1]);
	Table* table = db.getTable(sections[1]);
	if (table == nullptr) {
		throw std::invalid_argument("Table \"" + sections[1] + "\" does not exist!");
	}

	table->count(columnIndex - 1, sections[3]);
}


AggregateOperations stringToTypeOperations(const std::string& string) {
	if (string == "sum") return AggregateOperations::Sum;
	if (string == "min") return AggregateOperations::Min;
	if (string == "max") return AggregateOperations::Max;
	if (string == "product") return AggregateOperations::Product;
	throw std::invalid_argument("Invalid operation!");
}

void Commands::aggregate(Database& db, const std::vector<std::string>& sections) {
	if (sections.size() != 6) {
		throw std::invalid_argument("Usage: aggregate <table name> <search column n> <search value> <target column n> <operation>");
	}

	if (!isValidColumn(sections[2]) || !isValidColumn(sections[4])) {
		throw std::invalid_argument("Invalid column type!");
	}

	int columnIndex1 = std::stoi(sections[2]);
	int columnIndex2 = std::stoi(sections[4]);
	if (columnIndex1 <= 0 || columnIndex2 <= 0) {
		throw std::invalid_argument("Column index must be greater than 0!");
	}

	db.loadTable(sections[1]);
	Table* table = db.getTable(sections[1]);
	if (table == nullptr) {
		throw std::invalid_argument("Table \"" + sections[1] + "\" does not exist!");
	}

	table->aggregate(columnIndex1 - 1, sections[3], columnIndex2 - 1, stringToTypeOperations(sections[5]));
}

void Commands::help() {
	std::cout << "\n================================= HELP MENU =================================\n\n"
		<< "  import <file name>\n"
		<< "  showtables\n"
		<< "  describe <name>\n"
		<< "  print <name>\n"
		<< "  export <name> <file name>\n"
		<< "  select <column-n> <value> <table name>\n"
		<< "  addcolumn <table name> <column name> <column type>\n"
		<< "  update <table name> <search column n> <search value> <target column n> <target value>\n"
		<< "  delete <table name> <search column n> <search value>\n"
		<< "  insert <table name> <column 1> ... <column n>\n"
		<< "  innerjoin <table 1> <column n1> <table 2> <column n2>\n"
		<< "  rename <old name> <new name>\n"
		<< "  count <table name> <search column n> <search value>\n"
		<< "  aggregate <table name> <search column n> <search value> <target column n> <operation>\n"
		<< "  clear\n"
		<< "  exit\n\n"
		<< "=============================================================================\n";
}
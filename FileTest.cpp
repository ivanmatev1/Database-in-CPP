#include "Tests.hpp"
#include <iostream>
#include <cassert>
#include "Table.hpp"
#include "CellParser.hpp"

void Tests::fileTests() {
    std::cout << "--- Files Tests ---\n";

    Table t1("FilesTest");
    t1.addColumn("ID", CellType::Int);
    t1.addColumn("Name", CellType::String);
    t1.addColumn("Grade", CellType::Double);

    Row r1;
    r1.addCell(CellParser::createCell("1"));
    r1.addCell(CellParser::createCell("\"Ivan | Matev\""));
    r1.addCell(CellParser::createCell("5.50"));
    t1.insertRow(r1);

    Row r2;
    r2.addCell(CellParser::createCell("2"));
    r2.addCell(CellParser::createCell("\"Monika\""));
    r2.addCell(CellParser::createCell("NULL"));
    t1.insertRow(r2);

    t1.saveToFile("FilesTest.txt");
    std::cout << "[OK] Write!\n";


    Table t2("Empty");
    t2.loadFromFile("FilesTest.txt");
    std::cout << "[OK] Read!\n";


    assert(t2.count(0, "1") == 1);
    assert(t2.count(0, "2") == 1);
    assert(t2.count(0, "99") == 0);
    assert(t2.count(1, "\"Ivan | Matev\"") == 1);

    std::cout << "\n";
    t2.describe();
    t2.print();

    std::cout << "--- Success Files ---\n\n";
}
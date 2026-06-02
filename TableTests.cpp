#include "Tests.hpp"
#include <iostream>
#include <cassert>
#include "Table.hpp"
#include "CellParser.hpp"

void Tests::tableTests() {
    std::cout << "-- Table Tests --\n";
    Table db("Students");

    assert(db.addColumn("ID", CellType::Int) == true);
    assert(db.addColumn("Name", CellType::String) == true);
    assert(db.addColumn("Grade", CellType::Double) == true);
    std::cout << "[OK] Schema\n";

    Row r1;
    r1.addCell(CellParser::createCell("1"));
    r1.addCell(CellParser::createCell("\"Ivan\""));
    r1.addCell(CellParser::createCell("5.25"));
    assert(db.insertRow(r1) == true);

    Row r2;
    r2.addCell(CellParser::createCell("2"));
    r2.addCell(CellParser::createCell("\"Emo\""));
    r2.addCell(CellParser::createCell("NULL"));
    assert(db.insertRow(r2) == true);
    std::cout << "[OK] (insert)\n";

    Row r3_bad;
    r3_bad.addCell(CellParser::createCell("\"Three\""));
    r3_bad.addCell(CellParser::createCell("\"Mladen\""));
    r3_bad.addCell(CellParser::createCell("2.00"));
    assert(db.insertRow(r3_bad) == false);
    std::cout << "[OK] (type error)\n";

    assert(db.updateRows(0, "2", 2, "6.00") == 1);
    assert(db.updateRows(0, "2", 2, "\"Six\"") == 0);
    std::cout << "[OK] (update)\n";

    assert(db.deleteRows(0, "1") == 1);
    assert(db.deleteRows(0, "999") == 0);
    std::cout << "[OK] (delete)\n";

    db.print();

    std::cout << "\n--- Success Table ---\n\n";
}
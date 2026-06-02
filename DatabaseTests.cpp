#include <iostream>
#include <cassert>
#include "Table.hpp"
#include "CellParser.hpp"
#include "Database.hpp"
#include "Tests.hpp"

void Tests::databaseTests() {
    std::cout << "--- Database Tests ---\n\n";

    {
        Table t1("Students");
        t1.addColumn("ID", CellType::Int);
        t1.addColumn("Name", CellType::String);
        t1.addColumn("FacID", CellType::Int);

        Row r1; r1.addCell(CellParser::createCell("1")); r1.addCell(CellParser::createCell("\"Ivan\"")); r1.addCell(CellParser::createCell("101")); t1.insertRow(r1);
        Row r2; r2.addCell(CellParser::createCell("2")); r2.addCell(CellParser::createCell("\"Maria\"")); r2.addCell(CellParser::createCell("102")); t1.insertRow(r2);
        Row r3; r3.addCell(CellParser::createCell("3")); r3.addCell(CellParser::createCell("\"Peter\"")); r3.addCell(CellParser::createCell("NULL")); t1.insertRow(r3);
        t1.saveToFile("students_raw.txt");

        Table t2("Faculties");
        t2.addColumn("FacID", CellType::Int);
        t2.addColumn("FacName", CellType::String);

        Row f1; f1.addCell(CellParser::createCell("101")); f1.addCell(CellParser::createCell("\"FMI\"")); t2.insertRow(f1);
        Row f2; f2.addCell(CellParser::createCell("102")); f2.addCell(CellParser::createCell("\"FzF\"")); t2.insertRow(f2);
        Row f3; f3.addCell(CellParser::createCell("103")); f3.addCell(CellParser::createCell("\"HF\"")); t2.insertRow(f3);
        t2.saveToFile("faculties_raw.txt");
    }
    std::cout << "[OK] Test Files.\n";



    Database db("test_catalog.txt");

    db.importTable("students_raw.txt");
    db.importTable("faculties_raw.txt");

    bool caught = false;
    try {
        db.importTable("students_raw.txt");
    }
    catch (const std::invalid_argument&) {
        caught = true;
    }
    assert(caught && "double import!");
    std::cout << "[OK] Import!\n";

    db.showTables();


    db.rename("Students", "Alumni");

    caught = false;
    try {
        db.exportTable("Students", "should_fail.txt");
    }
    catch (const std::invalid_argument&) {
        caught = true;
    }
    assert(caught && "old name!");
    std::cout << "[OK] Rename!\n";


    db.exportTable("Alumni", "alumni_backup.txt");
    std::cout << "[OK] Export\n";

    db.innerJoin(2, 0, "Alumni", "Faculties");

    std::cout << "\n[OK] Inner Join!\n";
    std::cout << "\n--- Success Database ---\n\n";
}
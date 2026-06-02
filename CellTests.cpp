#include "Tests.hpp"
#include <iostream>
#include <cassert>
#include <stdexcept>
#include "CellParser.hpp"
#include "Cell.hpp"

bool throwsException(const std::string& invalidInput) {
    try {
        Cell* cell = CellParser::createCell(invalidInput);
        delete cell;
        return false;
    }
    catch (const std::invalid_argument&) {
        return true;
    }
}

void Tests::cellTests() {
    std::cout << "-- Cell Tests --\n";

    Cell* c1 = CellParser::createCell("123");
    assert(c1->getType() == CellType::Int);
    assert(c1->toString() == "123");
    delete c1;
    std::cout << "[OK] IntCell\n";

    Cell* c2 = CellParser::createCell("-12.23");
    assert(c2->getType() == CellType::Double);
    assert(c2->toString() == "-12.230000");
    delete c2;
    std::cout << "[OK] DoubleCell\n";

    Cell* c3 = CellParser::createCell("\"Hello \\\"World\\\"\"");
    assert(c3->getType() == CellType::String);
    assert(c3->toString() == "Hello \"World\"");
    delete c3;
    std::cout << "[OK] StringCell \n";

    Cell* c4 = CellParser::createCell("NULL");
    assert(c4->getType() == CellType::Null);
    assert(c4->toString() == "NULL");
    delete c4;
    std::cout << "[OK] NullCell\n";

    assert(throwsException("123a") == true);
    assert(throwsException("12.3.4") == true);
    assert(throwsException("\"Unclosed string") == true);
    assert(throwsException("\"Bad \\ string\"") == true);
    assert(throwsException("") == true);
    std::cout << "[OK] (Exceptions)\n";

    std::cout << "--- Success Cells ---\n\n";
}

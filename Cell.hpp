/**
 * @file Cell.h
 * @brief Generic cell interface.
 */

#pragma once
#include <string>
#include <stdexcept>

 /** @brief Represents the data type of a cell. */
enum class CellType {
    Int,    /**< Integer numeric type. */
    Double, /**< Floating-point numeric type. */
    String, /**< Text string type. */
    Null    /**< Empty or uninitialized cell. */
};

/** @brief Abstract base class for all cell types. */
class Cell {
public:
    virtual ~Cell() = default; /**< Virtual destructor. */

    /** @brief Prints the cell content to standard output. */
    virtual void print() const = 0;

    /** @return A string representation of the cell's content. */
    virtual std::string toString() const = 0;

    /** @return The specific CellType enum value. */
    virtual CellType getType() const = 0;

    /** @return A dynamically allocated deep copy of the cell. */
    virtual Cell* clone() const = 0;

    /**
     * @brief Retrieves the cell's numeric value.
     * @return The numeric value cast to a double.
     * @throws std::invalid_argument If the cell type is not numeric.
     */
    virtual double getNumericValue() const {
        throw std::invalid_argument("Not a numeric cell!");
    }
};
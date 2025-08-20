/**
 * @file Diagnostic.cpp
 * @brief Implements the Diagnostic class methods.
 */
#include "diagnostic.h"
#include <iostream>
/**
 * @brief Constructs a Diagnostic object.
 * @param id The diagnostic ID.
 * @param type The type of diagnostic.
 * @param value The value of the diagnostic.
 */
Diagnostic::Diagnostic(int id, const std::string& type, double value)
    : id(id), type(type), value(value) {}
/**
 * @brief Gets the diagnostic ID.
 * @return The diagnostic ID.
 */
int Diagnostic::getId() const { return id; }
/**
 * @brief Gets the diagnostic type.
 * @return The diagnostic type as a string.
 */
std::string Diagnostic::getType() const { return type; }
/**
 * @brief Gets the diagnostic value.
 * @return The value of the diagnostic.
 */
double Diagnostic::getValue() const { return value; }
/**
 * @brief Sets the diagnostic ID.
 * @param id The new diagnostic ID.
 */
void Diagnostic::setId(int id) { this->id = id; }
/**
 * @brief Sets the diagnostic type.
 * @param type The new diagnostic type.
 */
void Diagnostic::setType(const std::string &type) { this->type = type; }
/**
 * @brief Sets the diagnostic value.
 * @param value The new value.
 */
void Diagnostic::setValue(double value) {
    this->value = value;
}
/**
 * @brief Displays the diagnostic information to the console.
 */
void Diagnostic::display() const {
    std::cout << "[" << id << "] " << type << " = " << value << std::endl;
}
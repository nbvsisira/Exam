// Create a C++ class Diagnostic with fields: id(string), type(string), value(double).
// Supported types: "RPM", "EngineLoad", "CoolantTemp".
// Provide constructor, getters, setters, and a display() function.
#ifndef DIAGNOSTIC_H
#define DIAGNOSTIC_H
#include <string>
/**
 * @class Diagnostic
 * @brief Represents a diagnostic reading for a car.
 */
class Diagnostic {
public:
    /**
     * @brief Constructs a Diagnostic object.
     * @param id The diagnostic ID.
     * @param type The type of diagnostic (e.g., RPM, EngineLoad, CoolantTemp).
     * @param value The value of the diagnostic.
     */
    Diagnostic(int id, const std::string& type, double value);
    /**
     * @brief Gets the diagnostic ID.
     * @return The diagnostic ID.
     */
    int getId() const;
    /**
     * @brief Gets the diagnostic type.
     * @return The diagnostic type as a string.
     */
    std::string getType() const;
    /**
     * @brief Gets the diagnostic value.
     * @return The value of the diagnostic.
     */
    double getValue() const;
    /**
     * @brief Sets the diagnostic ID.
     * @param id The new diagnostic ID.
     */
    void setId(int id);
    /**
     * @brief Sets the diagnostic type.
     * @param type The new diagnostic type.
     */
    void setType(const std::string &type);
    /**
     * @brief Sets the diagnostic value.
     * @param value The new value.
     */
    void setValue(double value);
    /**
     * @brief Displays the diagnostic information to the console.
     */
    void display() const;
private:
    int id; /**< Diagnostic ID. */
    std::string type; /**< Diagnostic type. */
    double value; /**< Diagnostic value. */
};
#endif // DIAGNOSTIC_H
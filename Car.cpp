/**
 * @file Car.cpp
 * @brief Implements the Car class methods for diagnostics and performance monitoring.
 */
#include "Car.h"
#include <iostream>
/**
 * @brief Constructs a Car object with a given ID.
 * @param id The unique identifier for the car.
 */
Car::Car(int id) : id(id) {}
/**
 * @brief Gets the unique identifier of the car.
 * @return The car's ID.
 */
int Car::getId() const {
    return id;
}
/**
 * @brief Adds or updates a diagnostic value for the car.
 * @param diag The diagnostic data to add or update.
 */
void Car::addDiagnostic(const Diagnostic& diag) {
    diagnostics[diag.getType()] = diag.getValue();
}
/**
 * @brief Computes the performance score of the car based on diagnostics.
 * @return The calculated performance score.
 */
double Car::computePerformanceScore() const {
    double rpm = diagnostics.count("RPM") ? diagnostics.at("RPM") : 0;
    double engineLoad = diagnostics.count("EngineLoad") ? diagnostics.at("EngineLoad") : 0;
    double coolantTemp = diagnostics.count("CoolantTemp") ? diagnostics.at("CoolantTemp") : 0;

    return 100 - (rpm / 100 + engineLoad * 0.5 + (coolantTemp - 90) * 2);
}
/**
 * @brief Checks for any alerts based on the car's diagnostics and performance score.
 * @return A string message indicating the alert status.
 */
std::string Car::checkAlerts() const {
    double score = computePerformanceScore();
    if (score < 40) {
        return "Severe Engine Stress";
    }
    if (!diagnostics.count("RPM") || !diagnostics.count("EngineLoad") || !diagnostics.count("CoolantTemp")) {
        return "Sensor Failure Detected";
    }
    return "All Systems Normal";
}

/**
 * @file GarageMonitor.cpp
 * @brief Implements the GarageMonitor class methods.
 */
#include "GarageMonitor.h"
#include <iostream>
/**
 * @brief Adds a car to the garage.
 * @param car The car to add.
 */
void GarageMonitor::addCar(const Car& car) {
    cars.push_back(car);
}
/**
 * @brief Adds a diagnostic to all cars in the garage.
 * @param diag The diagnostic to add.
 */
void GarageMonitor::addDiagnostic(const Diagnostic& diag) {
    for (auto& car : cars) {
        car.addDiagnostic(diag);
    }
}
/**
 * @brief Prints the status of all cars in the garage.
 */
void GarageMonitor::printCarStatuses() const {
    for (const auto& car : cars) {
        std::cout << "Car ID: " << car.getId() << std::endl;
        std::cout << "Performance Score: " << car.computePerformanceScore() << std::endl;
        std::cout << "Alerts: " << car.checkAlerts() << std::endl;
    }
}
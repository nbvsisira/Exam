/**
 * @file main.cpp
 * @brief Loads diagnostics from a CSV file and uses GarageMonitor to print car statuses.
 */
#include "GarageMonitor.h"
#include <fstream>
#include <sstream>
/**
 * @brief Main entry point. Loads diagnostics and prints car statuses.
 * @return int Program exit code.
 */
int main() {
    GarageMonitor monitor;
    // Load diagnostics from CSV
    std::ifstream file("diagnostics.csv");
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream ss(line);
        std::string carIdStr, type;
        double value;
        std::getline(ss, carIdStr, ',');
        std::getline(ss, type, ',');
        ss >> value;
        int carId = 0;
        try {
            carId = std::stoi(carIdStr.substr(carIdStr.find_first_of("0123456789")));
        } catch (...) {
            carId = 0; // fallback if conversion fails
        }
        // Create Car if not exists
        Car car(carId);
        monitor.addCar(car);
        monitor.addDiagnostic(Diagnostic(carId, type, value));
    }
    // Print car statuses
    monitor.printCarStatuses();
    return 0;
}
// Create GarageMonitor class that manages multiple Car objects.
// - addDiagnostic(Diagnostic)
// - printCarStatuses()
#ifndef GARAGEMONITOR_H
#define GARAGEMONITOR_H
#include <vector>
#include "Car.h"
/**
 * @class GarageMonitor
 * @brief Manages multiple Car objects and their diagnostics.
 */
class GarageMonitor {
public:
    /**
     * @brief Adds a car to the garage.
     * @param car The car to add.
     */
    void addCar(const Car& car);
    /**
     * @brief Adds a diagnostic to all cars in the garage.
     * @param diag The diagnostic to add.
     */
    void addDiagnostic(const Diagnostic& diag);
    /**
     * @brief Prints the status of all cars in the garage.
     */
    void printCarStatuses() const;
private:
    std::vector<Car> cars; /**< List of cars in the garage. */
};
#endif // GARAGEMONITOR_H
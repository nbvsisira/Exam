#ifndef CAR_H
#define CAR_H
#include <string>
#include <map>
#include "diagnostic.h"
/**
 * @class Car
 * @brief Represents a car with diagnostic data and performance monitoring.
 */
class Car {
public:
    /**
     * @brief Constructs a Car object with a given ID.
     * @param id The unique identifier for the car.
     */
    Car(int id);
    /**
     * @brief Adds or updates a diagnostic value for the car.
     * @param diag The diagnostic data to add or update.
     */
    void addDiagnostic(const Diagnostic& diag);
    /**
     * @brief Computes the performance score of the car based on diagnostics.
     * @return The calculated performance score.
     */
    double computePerformanceScore() const;
    /**
     * @brief Checks for any alerts based on the car's diagnostics and performance score.
     * @return A string message indicating the alert status.
     */
    std::string checkAlerts() const;
    /**
     * @brief Gets the unique identifier of the car.
     * @return The car's ID.
     */
    int getId() const;
private:
    std::map<std::string, double> diagnostics; /**< Stores diagnostic type and value pairs. */
    int id; /**< Unique identifier for the car. */
};
#endif // CAR_H

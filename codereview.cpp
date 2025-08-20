
/**
 * @file CodeReview.cpp
 * @brief OOP-based vehicle diagnostic and fleet review system.
 */

#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <stdexcept>

/**
 * @class Vehicle
 * @brief Represents a vehicle with RPM, load, and temperature diagnostics.
 */
class Vehicle {
private:
    int rpm;   ///< Engine RPM
    int load;  ///< Engine load
    int temp;  ///< Coolant temperature
public:
    /**
     * @brief Construct a Vehicle with diagnostics.
     * @param rpm Engine RPM
     * @param load Engine load
     * @param temp Coolant temperature
     * @throws std::invalid_argument if any parameter is negative
     */
    Vehicle(int rpm, int load, int temp) : rpm(rpm), load(load), temp(temp) {
        if (rpm < 0 || load < 0 || temp < 0) {
            throw std::invalid_argument("Negative values are not allowed for vehicle parameters.");
        }
    }

    /**
     * @brief Calculate the vehicle's performance score.
     * @return The computed score as an int.
     */
    int getScore() const {
        // Constants for scoring
        const int baseScore = 100;
        const double loadFactor = 0.5;
        const int tempThreshold = 90;
        const int tempPenalty = 2;
        return baseScore - (rpm / 100 + static_cast<int>(load * loadFactor) + (temp - tempThreshold) * tempPenalty);
    }

    /**
     * @brief Check if the vehicle is in a severe engine stress state.
     * @return True if score < 40, else false.
     */
    bool isAlert() const {
        return getScore() < 40;
    }

    /**
     * @brief Print the vehicle's score and alert status.
     * @param index The vehicle's index in the fleet.
     */
    void printInfo(int index) const {
        std::cout << "Car " << index << " score=" << getScore() << std::endl;
        if (isAlert()) std::cout << "ALERT" << std::endl;
    }
};

/**
 * @class FleetManager
 * @brief Manages a fleet of vehicles and loads data from file.
 */
class FleetManager {
private:
    std::vector<Vehicle> vehicles; ///< List of vehicles in the fleet
public:
    /**
     * @brief Load vehicles from a file. Each line: rpm load temp
     * @param filename The file to load from.
     * @throws std::runtime_error if file cannot be opened or no valid data.
     */
    void loadFromFile(const std::string& filename) {
        std::ifstream infile(filename);
        if (!infile.is_open()) {
            throw std::runtime_error("Failed to open file: " + filename);
        }
        int rpm, load, temp;
        int lineNum = 0;
        while (infile >> rpm >> load >> temp) {
            lineNum++;
            try {
                vehicles.emplace_back(rpm, load, temp);
            } catch (const std::invalid_argument& e) {
                std::cerr << "Error in line " << lineNum << ": " << e.what() << std::endl;
            }
        }
        if (vehicles.empty()) {
            throw std::runtime_error("No valid vehicle data loaded from file.");
        }
    }

    /**
     * @brief Print the status of all vehicles in the fleet.
     */
    void reviewFleet() const {
        for (size_t i = 0; i < vehicles.size(); ++i) {
            vehicles[i].printInfo(static_cast<int>(i));
        }
    }
};

/**
 * @brief Main entry point. Loads vehicles from file and reviews fleet.
 * @return int Exit code.
 */
int main() {
    FleetManager manager;
    std::string filename = "vehicles.txt"; // Change filename as needed
    try {
        manager.loadFromFile(filename);
        manager.reviewFleet();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
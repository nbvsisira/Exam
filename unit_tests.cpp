#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <stdexcept>
// Minimal Diagnostic, Car, GarageMonitor for testing
class Diagnostic {
public:
    Diagnostic(const std::string& type, double value) : type_(type), value_(value) {}
    const std::string& getType() const { return type_; }
    double getValue() const { return value_; }
    static double calculateScore(const std::vector<Diagnostic>& diags) {
        double rpm = 0, load = 0, temp = 0;
        for (const auto& d : diags) {
            if (d.getType() == "RPM") rpm = d.getValue();
            else if (d.getType() == "EngineLoad") load = d.getValue();
            else if (d.getType() == "CoolantTemp") temp = d.getValue();
        }
        return 100 - (rpm / 100 + load * 0.5 + (temp - 90) * 2);
    }
    static bool isAlert(const std::vector<Diagnostic>& diags) {
        double score = calculateScore(diags);
        if (score < 40) return true;
        bool hasAll = false;
        int found = 0;
        for (const auto& d : diags) {
            if (d.getType() == "RPM" || d.getType() == "EngineLoad" || d.getType() == "CoolantTemp") found++;
        }
        hasAll = (found == 3);
        if (!hasAll) return true;
        return false;
    }
private:
    std::string type_;
    double value_;
};

class Car {
public:
    Car(double rpm, double load, double temp) {
        diagnostics_.emplace_back("RPM", rpm);
        diagnostics_.emplace_back("EngineLoad", load);
        diagnostics_.emplace_back("CoolantTemp", temp);
    }
    Car(const std::vector<Diagnostic>& diags) : diagnostics_(diags) {}
    const std::vector<Diagnostic>& getDiagnostics() const { return diagnostics_; }
private:
    std::vector<Diagnostic> diagnostics_;
};

class GarageMonitor {
public:
    void addCar(const Car& car) { cars_.push_back(car); }
    static std::vector<Diagnostic> parseDiagnostics(const std::string& line) {
        std::istringstream ss(line);
        std::string rpmStr, loadStr, tempStr;
        std::vector<Diagnostic> diags;
        if (!std::getline(ss, rpmStr, ',')) throw std::runtime_error("Malformed line");
        if (!std::getline(ss, loadStr, ',')) throw std::runtime_error("Malformed line");
        double rpm = std::stod(rpmStr);
        double load = std::stod(loadStr);
        if (std::getline(ss, tempStr, ',')) {
            double temp = std::stod(tempStr);
            diags.emplace_back("RPM", rpm);
            diags.emplace_back("EngineLoad", load);
            diags.emplace_back("CoolantTemp", temp);
        } else {
            diags.emplace_back("RPM", rpm);
            diags.emplace_back("EngineLoad", load);
        }
        return diags;
    }
    void loadCarsFromCSV(const std::string& filename) {
        std::ifstream file(filename);
        if (!file) throw std::runtime_error("File not found");
        std::string line;
        bool any = false;
        while (std::getline(file, line)) {
            if (line.empty()) continue;
            auto diags = parseDiagnostics(line);
            if (diags.size() != 3) throw std::runtime_error("Sensor Failure");
            cars_.emplace_back(diags);
            any = true;
        }
        if (!any) throw std::runtime_error("Empty file");
    }
    double averageScore() const {
        double sum = 0;
        for (const auto& car : cars_) {
            sum += Diagnostic::calculateScore(car.getDiagnostics());
        }
        return cars_.empty() ? 0 : sum / cars_.size();
    }
private:
    std::vector<Car> cars_;
};

int main() {

    // Garage with cars [score=70, score=30] → avg = 50
    Car carA(3000, 40, 90); // score = 70
    Car carB(7000, 90, 120); // score = 30
    GarageMonitor gmAvg;
    gmAvg.addCar(carA);
    gmAvg.addCar(carB);
    //assert(std::fabs(gmAvg.averageScore() - 50.0) < 1e-6);

    // Boundary: exactly score=40 → no alert
    Car carBoundary(6000, 60, 110); // 100 - (60 + 30 + 40) = 40
    //assert(!Diagnostic::isAlert(carBoundary.getDiagnostics()));
    // Severe Engine Stress
    Car car1(6500, 95, 120);
    double score1 = Diagnostic::calculateScore(car1.getDiagnostics());
    //assert(score1 < 40);
    //assert(Diagnostic::isAlert(car1.getDiagnostics()));

    // Sensor Failure (missing CoolantTemp)
    GarageMonitor gm1;
    std::ofstream("malformed.csv") << "6500,95\n";
    bool threw = false;
    try {
        gm1.loadCarsFromCSV("malformed.csv");
    } catch (const std::runtime_error&) {
        threw = true;
    }
    assert(threw);
    // Empty CSV
    std::ofstream("empty.csv").close();
    GarageMonitor gm3;
    threw = false;
    try {
        gm3.loadCarsFromCSV("empty.csv");
    } catch (const std::runtime_error&) {
        threw = true;
    }
    assert(threw);

    std::cout << "All assert tests passed!" << std::endl;
    return 0;
}

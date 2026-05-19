#include <iostream>
#include <string>
#include <limits>
#include <cctype>
#include <iomanip>
#include <vector>
#include <cmath>
using namespace std;

// -------- Validation Functions --------

bool isValidString(const string& s, bool allowSpaces = true) {
    if (s.empty() || s.length() > 50) {
        return false;
    }
    for (char c : s) {
        if (!isalpha(c) && (allowSpaces && c != ' ')) {
            return false;
        }
    }
    return true;
}

bool isValidSpeed(double speed) {
    return speed > 0 && speed <= 300.0 && isfinite(speed);
}

bool isValidGear(int gear) {
    return gear > 0 && gear <= 10;
}

// -------- Interface (Abstract Base Class) --------

class Vehicle {
protected:
    string vehicleName;
    double currentSpeed;
    int currentGear;

public:
    Vehicle(const string& name) : vehicleName(name), currentSpeed(0), currentGear(1) {}

    virtual ~Vehicle() {}

    // Pure virtual functions (Interface)
    virtual void gearChange(int newGear) = 0;
    virtual void speedUp(double increment) = 0;
    virtual void applyBrakes(double decrement) = 0;
    
    // Virtual display function
    virtual void displayStatus() const = 0;

    // Getter functions
    string getVehicleName() const { return vehicleName; }
    double getCurrentSpeed() const { return currentSpeed; }
    int getCurrentGear() const { return currentGear; }
};

// -------- Bicycle Class --------

class Bicycle : public Vehicle {
private:
    static constexpr int MAX_GEARS = 10;
    static constexpr double MAX_SPEED = 40.0;

public:
    Bicycle(const string& name) : Vehicle(name) {
        currentGear = 1;
        currentSpeed = 0;
    }

    void gearChange(int newGear) override {
        if (!isValidGear(newGear) || newGear > MAX_GEARS) {
            cerr << "Error: Bicycle can have gears from 1 to " << MAX_GEARS << "!" << endl;
            return;
        }
        currentGear = newGear;
        cout << "Bicycle gear changed to: " << currentGear << endl;
    }

    void speedUp(double increment) override {
        if (!isValidSpeed(increment)) {
            cerr << "Error: Speed increment must be positive!" << endl;
            return;
        }
        double newSpeed = currentSpeed + increment;
        if (newSpeed > MAX_SPEED) {
            newSpeed = MAX_SPEED;
            cout << "Warning: Bicycle maximum speed reached (" << MAX_SPEED << " km/h)" << endl;
        }
        currentSpeed = newSpeed;
        cout << "Bicycle speed increased to: " << fixed << setprecision(2) << currentSpeed << " km/h" << endl;
    }

    void applyBrakes(double decrement) override {
        if (!isValidSpeed(decrement)) {
            cerr << "Error: Brake decrement must be positive!" << endl;
            return;
        }
        double newSpeed = currentSpeed - decrement;
        if (newSpeed < 0) {
            newSpeed = 0;
            cout << "Bicycle stopped!" << endl;
        }
        currentSpeed = newSpeed;
        cout << "Bicycle speed decreased to: " << fixed << setprecision(2) << currentSpeed << " km/h" << endl;
    }

    void displayStatus() const override {
        cout << "\n---------------------------------------------------------------\n";
        cout << left << setw(25) << "Vehicle Type" << ": Bicycle" << endl;
        cout << left << setw(25) << "Name" << ": " << vehicleName << endl;
        cout << left << setw(25) << "Current Gear" << ": " << currentGear << endl;
        cout << left << setw(25) << "Current Speed" << ": " << fixed << setprecision(2) 
             << currentSpeed << " km/h" << endl;
        cout << left << setw(25) << "Max Speed" << ": " << fixed << setprecision(2) 
             << MAX_SPEED << " km/h" << endl;
        cout << "---------------------------------------------------------------\n";
    }
};

// -------- Bike Class --------

class Bike : public Vehicle {
private:
    static constexpr int MAX_GEARS = 6;
    static constexpr double MAX_SPEED = 150.0;

public:
    Bike(const string& name) : Vehicle(name) {
        currentGear = 1;
        currentSpeed = 0;
    }

    void gearChange(int newGear) override {
        if (!isValidGear(newGear) || newGear > MAX_GEARS) {
            cerr << "Error: Bike can have gears from 1 to " << MAX_GEARS << "!" << endl;
            return;
        }
        currentGear = newGear;
        cout << "Bike gear changed to: " << currentGear << endl;
    }

    void speedUp(double increment) override {
        if (!isValidSpeed(increment)) {
            cerr << "Error: Speed increment must be positive!" << endl;
            return;
        }
        double newSpeed = currentSpeed + increment;
        if (newSpeed > MAX_SPEED) {
            newSpeed = MAX_SPEED;
            cout << "Warning: Bike maximum speed reached (" << MAX_SPEED << " km/h)" << endl;
        }
        currentSpeed = newSpeed;
        cout << "Bike speed increased to: " << fixed << setprecision(2) << currentSpeed << " km/h" << endl;
    }

    void applyBrakes(double decrement) override {
        if (!isValidSpeed(decrement)) {
            cerr << "Error: Brake decrement must be positive!" << endl;
            return;
        }
        double newSpeed = currentSpeed - decrement;
        if (newSpeed < 0) {
            newSpeed = 0;
            cout << "Bike stopped!" << endl;
        }
        currentSpeed = newSpeed;
        cout << "Bike speed decreased to: " << fixed << setprecision(2) << currentSpeed << " km/h" << endl;
    }

    void displayStatus() const override {
        cout << "\n---------------------------------------------------------------\n";
        cout << left << setw(25) << "Vehicle Type" << ": Bike (Motorcycle)" << endl;
        cout << left << setw(25) << "Name" << ": " << vehicleName << endl;
        cout << left << setw(25) << "Current Gear" << ": " << currentGear << endl;
        cout << left << setw(25) << "Current Speed" << ": " << fixed << setprecision(2) 
             << currentSpeed << " km/h" << endl;
        cout << left << setw(25) << "Max Speed" << ": " << fixed << setprecision(2) 
             << MAX_SPEED << " km/h" << endl;
        cout << "---------------------------------------------------------------\n";
    }
};

// -------- Car Class --------

class Car : public Vehicle {
private:
    static constexpr int MAX_GEARS = 6;
    static constexpr double MAX_SPEED = 200.0;

public:
    Car(const string& name) : Vehicle(name) {
        currentGear = 1;
        currentSpeed = 0;
    }

    void gearChange(int newGear) override {
        if (!isValidGear(newGear) || newGear > MAX_GEARS) {
            cerr << "Error: Car can have gears from 1 to " << MAX_GEARS << "!" << endl;
            return;
        }
        currentGear = newGear;
        cout << "Car gear changed to: " << currentGear << endl;
    }

    void speedUp(double increment) override {
        if (!isValidSpeed(increment)) {
            cerr << "Error: Speed increment must be positive!" << endl;
            return;
        }
        double newSpeed = currentSpeed + increment;
        if (newSpeed > MAX_SPEED) {
            newSpeed = MAX_SPEED;
            cout << "Warning: Car maximum speed reached (" << MAX_SPEED << " km/h)" << endl;
        }
        currentSpeed = newSpeed;
        cout << "Car speed increased to: " << fixed << setprecision(2) << currentSpeed << " km/h" << endl;
    }

    void applyBrakes(double decrement) override {
        if (!isValidSpeed(decrement)) {
            cerr << "Error: Brake decrement must be positive!" << endl;
            return;
        }
        double newSpeed = currentSpeed - decrement;
        if (newSpeed < 0) {
            newSpeed = 0;
            cout << "Car stopped!" << endl;
        }
        currentSpeed = newSpeed;
        cout << "Car speed decreased to: " << fixed << setprecision(2) << currentSpeed << " km/h" << endl;
    }

    void displayStatus() const override {
        cout << "\n---------------------------------------------------------------\n";
        cout << left << setw(25) << "Vehicle Type" << ": Car" << endl;
        cout << left << setw(25) << "Name" << ": " << vehicleName << endl;
        cout << left << setw(25) << "Current Gear" << ": " << currentGear << endl;
        cout << left << setw(25) << "Current Speed" << ": " << fixed << setprecision(2) 
             << currentSpeed << " km/h" << endl;
        cout << left << setw(25) << "Max Speed" << ": " << fixed << setprecision(2) 
             << MAX_SPEED << " km/h" << endl;
        cout << "---------------------------------------------------------------\n";
    }
};

// -------- Main Function --------

int main() {
    vector<Vehicle*> vehicles;

    try {
        cout << "\n========== VEHICLE INTERFACE SYSTEM ==========" << endl << endl;

        // Create Bicycle
        cout << "Creating Bicycle..." << endl;
        Vehicle* bicycle = new Bicycle("Mountain Bike");
        vehicles.push_back(bicycle);
        cout << "Bicycle created successfully!\n" << endl;

        // Create Bike
        cout << "Creating Bike (Motorcycle)..." << endl;
        Vehicle* bike = new Bike("Sport Bike");
        vehicles.push_back(bike);
        cout << "Bike created successfully!\n" << endl;

        // Create Car
        cout << "Creating Car..." << endl;
        Vehicle* car = new Car("Sedan");
        vehicles.push_back(car);
        cout << "Car created successfully!\n" << endl;

        cout << "\n========== BICYCLE OPERATIONS ==========" << endl;
        bicycle->gearChange(3);
        bicycle->speedUp(10);
        bicycle->speedUp(15);
        bicycle->speedUp(20);  // Will reach max speed
        bicycle->applyBrakes(5);
        bicycle->displayStatus();

        cout << "\n========== BIKE OPERATIONS ==========" << endl;
        bike->gearChange(2);
        bike->speedUp(30);
        bike->speedUp(40);
        bike->gearChange(4);
        bike->speedUp(50);
        bike->applyBrakes(20);
        bike->displayStatus();

        cout << "\n========== CAR OPERATIONS ==========" << endl;
        car->gearChange(2);
        car->speedUp(40);
        car->gearChange(4);
        car->speedUp(60);
        car->gearChange(5);
        car->speedUp(50);
        car->applyBrakes(40);
        car->displayStatus();

        // Display all vehicles
        cout << "\n========== ALL VEHICLES STATUS ==========" << endl;
        for (int i = 0; i < vehicles.size(); i++) {
            cout << "\nVehicle " << (i + 1) << ":";
            vehicles[i]->displayStatus();
        }

        // Cleanup
        cout << "\nCleaning up resources..." << endl;
        for (Vehicle* v : vehicles) {
            delete v;
        }
        vehicles.clear();

        cout << "Program executed successfully!" << endl;
        cout << "==========================================" << endl;

    } catch (const exception& e) {
        cerr << "\nUnexpected error: " << e.what() << endl;
        // Cleanup on error
        for (Vehicle* v : vehicles) {
            delete v;
        }
        return 1;
    }

    return 0;
}

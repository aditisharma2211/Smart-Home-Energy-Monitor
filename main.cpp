
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// Base class
class Appliance {
protected:
    string name;
    double ratedLimit;
    int operatingHours;

public:
    Appliance(string applianceName, double limit, int hours) {
        name = applianceName;
        ratedLimit = limit;
        operatingHours = hours;
    }

    virtual double power() const = 0;

    string getName() const {
        return name;
    }

    double getRatedLimit() const {
        return ratedLimit;
    }

    int getOperatingHours() const {
        return operatingHours;
    }

    double energyConsumed() const {
        return (power() * operatingHours) / 1000.0;
    }

    bool isOverLimit() const {
        return power() > ratedLimit;
    }

    virtual ~Appliance() {}
};


// Derived class
class Heater : public Appliance {
    double actualPower;

public:
    Heater(int hours, double powerValue)
        : Appliance("Heater", 1800, hours) {
        actualPower = powerValue;
    }

    double power() const override {
        return actualPower;
    }
};


class Cooler : public Appliance {
    double actualPower;

public:
    Cooler(int hours, double powerValue)
        : Appliance("Cooler", 1800, hours) {
        actualPower = powerValue;
    }

    double power() const override {
        return actualPower;
    }
};


class Light : public Appliance {
    double actualPower;

public:
    Light(int hours, double powerValue)
        : Appliance("Light", 25, hours) {
        actualPower = powerValue;
    }

    double power() const override {
        return actualPower;
    }
};


int main() {
    double powerValue;
    int hours;

    cout << "\nSMART HOME ENERGY MONITOR\n\n";

    cout << "HEATER\n";
    cout << "Enter actual power (W): ";
    cin >> powerValue;
    cout << "Enter operating hours: ";
    cin >> hours;

    Heater heater(hours, powerValue);

    cout << "\nCOOLER\n";
    cout << "Enter actual power (W): ";
    cin >> powerValue;
    cout << "Enter operating hours: ";
    cin >> hours;

    Cooler cooler(hours, powerValue);

    cout << "\nLIGHT\n";
    cout << "Enter actual power (W): ";
    cin >> powerValue;
    cout << "Enter operating hours: ";
    cin >> hours;

    Light light(hours, powerValue);

    Appliance* home[3] = {&heater, &cooler, &light};

    double totalEnergy = 0;

    cout << "\n\nENERGY CONSUMPTION REPORT\n\n";

    cout << left << setw(12) << "Appliance"
         << right << setw(12) << "Power(W)"
         << setw(12) << "Hours"
         << setw(15) << "Energy(kWh)" << '\n';

    for (int i = 0; i < 3; i++) {

        double energy = home[i]->energyConsumed();
        totalEnergy += energy;

        cout << left << setw(12) << home[i]->getName()
             << right << setw(12) << home[i]->power()
             << setw(12) << home[i]->getOperatingHours()
             << setw(15) << fixed << setprecision(2) << energy
             << '\n';

        if (home[i]->isOverLimit()) {
            cout << "WARNING: " << home[i]->getName()
                 << " is above its rated limit of "
                 << home[i]->getRatedLimit() << "W.\n";
        }
        else {
            cout << "Status: Within the rated power limit.\n";
        }

        cout << '\n';
    }

    cout << "Total daily energy consumption: "
         << fixed << setprecision(2) << totalEnergy << " kWh\n";

    return 0;
}

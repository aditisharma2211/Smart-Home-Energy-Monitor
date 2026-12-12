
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
        ratedLimit = limit; // Cannot be changed later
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


class Heater : public Appliance {
public:
    Heater() : Appliance("Heater", 1800, 4) {}

    double power() const override {
        return 2000;
    }
};


class Cooler : public Appliance {
public:
    Cooler() : Appliance("Cooler", 1800, 8) {}

    double power() const override {
        return 1500;
    }
};


class Light : public Appliance {
public:
    Light() : Appliance("Light", 25, 6) {}

    double power() const override {
        return 20;
    }
};

int main() {
    Heater heater;
    Cooler cooler;
    Light light;

    Appliance* home[3] = {&heater, &cooler, &light};  //array of object

    double totalEnergy = 0;

    cout << "\nSMART HOME ENERGY MONITOR\n\n";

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

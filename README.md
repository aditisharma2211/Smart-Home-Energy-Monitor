# Smart Home Appliance Energy Monitor

A beginner-friendly C++ console project that calculates appliance-wise
electricity use and checks power limits.

# Overview

The program monitors three sample appliances: **Heater, Cooler, and
Light**. It calculates daily energy consumption in kWh, displays each
appliance's status, and shows the total.

> This is a software simulation using fixed sample values. It does not
> connect to real appliances or sensors.

# Sample Data

  Appliance      Power   Hours   Rated limit
  ----------- -------- ------- -------------
  Heater        2000 W       4        1800 W
  Cooler        1500 W       8        1800 W
  Light           20 W       6          25 W

**Formula:** `Energy (kWh) = Power (W) × Hours ÷ 1000`

## How It Works

``` mermaid
flowchart TD
    A([Start]) --> B[Create Heater, Cooler and Light objects]
    B --> C[Store objects in an Appliance pointer array]
    C --> D[Read each appliance's power and operating hours]
    D --> E[Calculate energy in kWh]
    E --> F{Power above rated limit?}
    F -- Yes --> G[Display warning]
    F -- No --> H[Display within-limit status]
    G --> I[Add energy to total]
    H --> I
    I --> J{More appliances?}
    J -- Yes --> D
    J -- No --> K[Display total daily energy]
    K --> L([End])
```

## OOP Concepts Used

-   **Classes and objects:** `Appliance`, `Heater`, `Cooler`, and
    `Light`.
-   **Inheritance:** The three appliance classes inherit from
    `Appliance`.
-   **Abstraction:** `power()` is a pure virtual function.
-   **Function overriding and runtime polymorphism:** Each appliance
    provides its own `power()` implementation.
-   **Encapsulation:** Data and related functions are grouped inside
    classes.
-   **Constructor and constant member:** Appliance details are
    initialized when an object is created.
-   **Array of base-class pointers:** One array stores all three
    appliance objects.

## Build and Run

Make sure a C++ compiler such as `g++` is installed. Save the source
file as `main.cpp`, then run:

``` bash
g++ main.cpp -o energy_monitor
```

On Windows:

``` bash
energy_monitor.exe
```

On Linux/macOS:

``` bash
./energy_monitor
```

## Expected Result

  Appliance            Energy
  ----------- ---------------
  Heater             8.00 kWh
  Cooler            12.00 kWh
  Light              0.12 kWh
  **Total**     **20.12 kWh**

The Heater displays a warning because its power (2000 W) is above its
rated limit (1800 W).

## Future Scope

-   Read live values from energy sensors.
-   Connect an ESP32 or Arduino-compatible board.
-   Display readings on a dashboard and store usage history.

## Conclusion

This project demonstrates basic C++ OOP concepts through a simple
energy-monitoring simulation. It calculates daily energy use and checks
whether each appliance exceeds its configured power limit.

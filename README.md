# IoT Gateway & Data Aggregator Engine

![C++ Standard](https://img.shields.io/badge/C%2B%2B-14%2F17%2F20-blue.svg)
![Architecture](https://img.shields.io/badge/Architecture-OOP%20%7C%20Polymorphism-green.svg)
![Author](https://img.shields.io/badge/Author-Mahsa%20Maleki-orange.svg)

An object-oriented **IoT Gateway Engine** developed in Modern C++ to manage, analyze, and aggregate environmental sensor node data in real time. Built with dynamic memory structures, custom logging, and emergency warning triggers.

---

## Key Features

* **Polymorphic Node Architecture:** Abstract `IoTDevice` base class enabling seamless extension for various hardware sensors (`AirQualitySensor`, `SmokeSensor`).
* **Signature Design & Namespacing:** Encapsulated under the custom `MahsaEngine::IoT` namespace.
* **Fluent API Pattern:** Supports method chaining for node management routines.
* **Custom Dynamic Linked List:** Direct heap memory management using node chains with strict RAII cleanup to guarantee zero memory leaks.
* **ANSI Colorized Terminal Logger:** Built-in `Logger` utility providing formatted logging for operational diagnostics (`INFO`, `WARN`, `ERROR`, `SUCCESS`).
* **Real-Time Safety Checks:** Automatic detection of critical thresholds (e.g., Unhealthy AQI or Dangerous Smoke PPM levels) across monitored zones.

---

## System Architecture

```text
               +-------------------+
               |  IoTDevice (Base) |
               +-------------------+
                         |
        +----------------+----------------+
        |                                 |
+-------------------+           +-------------------+
| AirQualitySensor  |           |    SmokeSensor    |
+-------------------+           +-------------------+
        |                                 |
        +----------------+----------------+
                         |
                         v
             +-----------------------+
             |   DeviceNode (List)   |
             +-----------------------+
                         |
                         v
             +-----------------------+
             |      IoTGateway       |
             +-----------------------+
			 
			 
/*
 * ============================================================================
 * Project   : IoT-Gateway-Engine
 * Author    : Mahsa Maleki (GitHub: mahsa79m)
 * Standard  : Modern C++ (C++20/C++23)
 * Design    : Polymorphic Linked Node System with Fluent API & RAII Logging
 * ============================================================================
 */

#include <iostream>
#include <string>
#include <limits>

namespace MahsaEngine {
    namespace IoT {

    // --- ANSI Color Codes for Terminal Output ---
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define CYAN    "\033[36m"
#define BOLD    "\033[1m"

/**
 * @class Logger
 * @brief Personal signature utility class for structured and colored console logging.
 */
    class Logger {
    public:
        enum Level { INFO, WARN, ERROR, SUCCESS };

        static void log(Level lvl, const std::string& msg) {
            std::cout << "[MahsaEngine::IoT] ";
            switch (lvl) {
            case INFO:    std::cout << BLUE << "[INFO] " << RESET; break;
            case WARN:    std::cout << YELLOW << "[WARN] " << RESET; break;
            case ERROR:   std::cout << RED << "[ERROR] " << RESET; break;
            case SUCCESS: std::cout << GREEN << "[SUCCESS] " << RESET; break;
            }
            std::cout << msg << std::endl;
        }
    };

    /**
     * @class IoTDevice
     * @brief Abstract base class representing a generic IoT sensor node.
     */
    class IoTDevice {
    protected:
        std::string deviceID;
        std::string location;

    public:
        IoTDevice(std::string id, std::string loc) : deviceID(id), location(loc) {}
        virtual ~IoTDevice() {}

        std::string getID() const { return deviceID; }
        std::string getLocation() const { return location; }

        virtual void readData() = 0;
        virtual void printStatus() const = 0;
        virtual int getType() const = 0;
        virtual bool isCritical() const = 0;
        virtual IoTDevice* clone() const = 0;
    };

    /**
     * @class AirQualitySensor
     * @brief Concrete sensor class for tracking AQI metrics.
     */
    class AirQualitySensor : public IoTDevice {
    private:
        int aqiValue;

    public:
        AirQualitySensor(std::string id, std::string loc, int aqi = 50)
            : IoTDevice(id, loc), aqiValue(aqi) {}

        void setAQI(int value) {
            if (value < 0) value = 0;
            aqiValue = value;
        }

        int getAQI() const { return aqiValue; }

        void readData() override {
            std::cout << "Enter updated AQI value for [" << deviceID << "]: ";
            std::cin >> aqiValue;
        }

        void printStatus() const override {
            std::cout << "[Air Quality Sensor] ID: " << deviceID
                << " | Zone: " << location
                << " | AQI: " << aqiValue;
            if (aqiValue > 150) {
                std::cout << RED << " (UNHEALTHY/CRITICAL)" << RESET;
            }
            else if (aqiValue > 100) {
                std::cout << YELLOW << " (MODERATE WARNING)" << RESET;
            }
            else {
                std::cout << GREEN << " (GOOD)" << RESET;
            }
            std::cout << std::endl;
        }

        int getType() const override { return 1; }

        bool isCritical() const override {
            return aqiValue > 150;
        }

        IoTDevice* clone() const override {
            return new AirQualitySensor(*this);
        }
    };

    /**
     * @class SmokeSensor
     * @brief Concrete sensor class for tracking smoke density (PPM).
     */
    class SmokeSensor : public IoTDevice {
    private:
        int smokePPM;

    public:
        SmokeSensor(std::string id, std::string loc, int ppm = 0)
            : IoTDevice(id, loc), smokePPM(ppm) {}

        void setPPM(int ppm) { smokePPM = ppm; }
        int getPPM() const { return smokePPM; }

        void readData() override {
            std::cout << "Enter updated Smoke PPM for [" << deviceID << "]: ";
            std::cin >> smokePPM;
        }

        void printStatus() const override {
            std::cout << "[Smoke Sensor]       ID: " << deviceID
                << " | Zone: " << location
                << " | Smoke PPM: " << smokePPM;
            if (smokePPM > 300) {
                std::cout << RED << " (DANGER: SMOKE DETECTED!)" << RESET;
            }
            else {
                std::cout << GREEN << " (NORMAL)" << RESET;
            }
            std::cout << std::endl;
        }

        int getType() const override { return 2; }

        bool isCritical() const override {
            return smokePPM > 300;
        }

        IoTDevice* clone() const override {
            return new SmokeSensor(*this);
        }
    };

    struct DeviceNode {
        IoTDevice* device;
        DeviceNode* next;
        DeviceNode(IoTDevice* dev) : device(dev), next(nullptr) {}
    };

    /**
     * @class IoTGateway
     * @brief Manages nodes using a custom linked list and a Fluent API design pattern.
     */
    class IoTGateway {
    private:
        DeviceNode* head;

    public:
        IoTGateway() : head(nullptr) {}

        ~IoTGateway() { clearAll(); }

        bool exists(const std::string& id) const {
            DeviceNode* curr = head;
            while (curr) {
                if (curr->device->getID() == id) return true;
                curr = curr->next;
            }
            return false;
        }

        // Signature Fluent API Style: returns reference for method chaining
        IoTGateway& registerDevice(const IoTDevice* dev) {
            if (!dev || exists(dev->getID())) {
                Logger::log(Logger::ERROR, "Device ID already registered or invalid!");
                return *this;
            }
            DeviceNode* newNode = new DeviceNode(dev->clone());
            if (!head) {
                head = newNode;
            }
            else {
                DeviceNode* temp = head;
                while (temp->next) temp = temp->next;
                temp->next = newNode;
            }
            Logger::log(Logger::SUCCESS, "Device [" + dev->getID() + "] registered successfully.");
            return *this;
        }

        bool removeDevice(const std::string& id) {
            if (!head) return false;
            if (head->device->getID() == id) {
                DeviceNode* temp = head;
                head = head->next;
                delete temp->device;
                delete temp;
                return true;
            }
            DeviceNode* curr = head;
            while (curr->next) {
                if (curr->next->device->getID() == id) {
                    DeviceNode* temp = curr->next;
                    curr->next = temp->next;
                    delete temp->device;
                    delete temp;
                    return true;
                }
                curr = curr->next;
            }
            return false;
        }

        void printAllDevices() const {
            if (!head) {
                Logger::log(Logger::WARN, "No devices registered in Gateway.");
                return;
            }
            std::cout << CYAN << "\n--- Connected IoT Nodes Status (mahsa79m) ---" << RESET << std::endl;
            DeviceNode* curr = head;
            while (curr) {
                curr->device->printStatus();
                curr = curr->next;
            }
        }

        void updateDeviceData(const std::string& id) {
            DeviceNode* curr = head;
            while (curr) {
                if (curr->device->getID() == id) {
                    curr->device->readData();
                    Logger::log(Logger::SUCCESS, "Data updated successfully.");
                    return;
                }
                curr = curr->next;
            }
            Logger::log(Logger::ERROR, "Device not found!");
        }

        void processCriticalAlerts() const {
            std::cout << RED << BOLD << "\n--- EMERGENCY ALERT SYSTEM CHECK ---" << RESET << std::endl;
            DeviceNode* curr = head;
            bool alertTriggered = false;
            while (curr) {
                if (curr->device->isCritical()) {
                    alertTriggered = true;
                    std::cout << RED << "[ALERT TRIGGERED] Zone: " << curr->device->getLocation() << " -> ";
                    curr->device->printStatus();
                }
                curr = curr->next;
            }
            if (!alertTriggered) {
                Logger::log(Logger::SUCCESS, "All environmental levels are within safe parameters.");
            }
        }

        void clearAll() {
            while (head) {
                DeviceNode* temp = head;
                head = head->next;
                delete temp->device;
                delete temp;
            }
            head = nullptr;
        }
    };

} // namespace MahsaEngine::IoT
}
// ==========================================
// Main Application Entry Point
// ==========================================
template <typename T>
T getSafeInput(const std::string& prompt) {
    T val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val) return val;
        std::cout << RED << "Invalid input! Please enter valid value." << RESET << std::endl;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

int main() {
    MahsaEngine::IoT::IoTGateway gateway;
    int choice = -1;

    while (choice != 0) {
        std::cout << BLUE << BOLD << "\n=================================================" << RESET << std::endl;
        std::cout << BLUE << BOLD << "    MahsaMaleki (mahsa79m) IoT Gateway System    " << RESET << std::endl;
        std::cout << BLUE << BOLD << "=================================================" << RESET << std::endl;
        std::cout << "  1. Register New Device\n";
        std::cout << "  2. View All Connected Devices\n";
        std::cout << "  3. Update Sensor Data\n";
        std::cout << "  4. Run Critical Safety Check\n";
        std::cout << "  5. Remove Device\n";
        std::cout << "  6. Clear All Gateway Data\n";
        std::cout << RED << "  0. Exit\n" << RESET;
        std::cout << BLUE << "-------------------------------------------------" << RESET << std::endl;

        choice = getSafeInput<int>("Select Option [0-6]: ");

        switch (choice) {
        case 1: {
            std::cout << "\nDevice Type: 1. Air Quality Sensor | 2. Smoke Sensor\n";
            int type = getSafeInput<int>("Select Type [1-2]: ");
            std::string id = getSafeInput<std::string>("Enter Device ID (e.g., SENS-101): ");
            std::string loc = getSafeInput<std::string>("Enter Location Zone (e.g., Zone-A): ");

            if (type == 1) {
                int aqi = getSafeInput<int>("Initial AQI Value: ");
                MahsaEngine::IoT::AirQualitySensor sensor(id, loc, aqi);
                gateway.registerDevice(&sensor); // Fluent API style support
            }
            else if (type == 2) {
                int ppm = getSafeInput<int>("Initial Smoke PPM: ");
                MahsaEngine::IoT::SmokeSensor sensor(id, loc, ppm);
                gateway.registerDevice(&sensor);
            }
            else {
                MahsaEngine::IoT::Logger::log(MahsaEngine::IoT::Logger::ERROR, "Invalid sensor type!");
            }
            break;
        }
        case 2:
            gateway.printAllDevices();
            break;
        case 3: {
            std::string id = getSafeInput<std::string>("Enter Device ID to update: ");
            gateway.updateDeviceData(id);
            break;
        }
        case 4:
            gateway.processCriticalAlerts();
            break;
        case 5: {
            std::string id = getSafeInput<std::string>("Enter Device ID to remove: ");
            if (gateway.removeDevice(id))
                MahsaEngine::IoT::Logger::log(MahsaEngine::IoT::Logger::SUCCESS, "Device removed.");
            else
                MahsaEngine::IoT::Logger::log(MahsaEngine::IoT::Logger::ERROR, "Device ID not found.");
            break;
        }
        case 6:
            gateway.clearAll();
            MahsaEngine::IoT::Logger::log(MahsaEngine::IoT::Logger::SUCCESS, "Gateway memory cleared.");
            break;
        case 0:
            MahsaEngine::IoT::Logger::log(MahsaEngine::IoT::Logger::INFO, "Shutting down IoT Gateway...");
            break;
        default:
            MahsaEngine::IoT::Logger::log(MahsaEngine::IoT::Logger::ERROR, "Invalid choice!");
        }
    }

    return 0;
}
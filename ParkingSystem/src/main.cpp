#include "../include/ParkingSystem.h"
#include <iostream>
#include <cstring>
#include <cctype>

// Utility functions
void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void printHeader() {
    std::cout << "\n";
    std::cout << "========================================\n";
    std::cout << "   SMART PARKING ALLOCATION SYSTEM\n";
    std::cout << "========================================\n";
}

void printMenu() {
    std::cout << "\n--- Main Menu ---\n";
    std::cout << "1. Setup System (Initialize Zones)\n";
    std::cout << "2. Register Vehicle\n";
    std::cout << "3. Request Parking\n";
    std::cout << "4. Allocate Parking Slot\n";
    std::cout << "5. Occupy Slot (Mark as Occupied)\n";
    std::cout << "6. Release Slot (Mark as Released)\n";
    std::cout << "7. Cancel Request\n";
    std::cout << "8. Rollback Last K Allocations\n";
    std::cout << "9. View System Status\n";
    std::cout << "10. View All Zones\n";
    std::cout << "11. View All Requests\n";
    std::cout << "12. View Analytics Report\n";
    std::cout << "13. Exit\n";
    std::cout << "----------------------------------------\n";
    std::cout << "Enter your choice (1-13): ";
}

void readString(const char* prompt, char* buffer, int maxLen) {
    std::cout << prompt;
    std::cin.ignore(1000, '\n');
    std::cin.getline(buffer, maxLen);
}

int readInt(const char* prompt) {
    int value;
    std::cout << prompt;
    std::cin >> value;
    return value;
}

// Menu option handlers
void setupSystem(ParkingSystem*& system) {
    std::cout << "\n--- System Setup ---\n";
    
    int numZones = readInt("Enter number of zones: ");
    if (numZones <= 0 || numZones > 100) {
        std::cout << "Invalid number of zones. Must be 1-100.\n";
        return;
    }
    
    int slotsPerZone = readInt("Enter number of slots per zone: ");
    if (slotsPerZone <= 0 || slotsPerZone > 500) {
        std::cout << "Invalid number of slots. Must be 1-500.\n";
        return;
    }
    
    // Delete old system if exists
    if (system) delete system;
    
    system = new ParkingSystem(numZones, slotsPerZone);
    std::cout << "\nSystem initialized with " << numZones << " zones and "
              << slotsPerZone << " slots per zone.\n";
}

void registerVehicle(ParkingSystem* system) {
    if (!system) {
        std::cout << "Error: System not initialized. Setup system first.\n";
        return;
    }
    
    std::cout << "\n--- Register Vehicle ---\n";
    char licensePlate[50];
    readString("Enter vehicle license plate: ", licensePlate, sizeof(licensePlate));
    
    int preferredZone = readInt("Enter preferred zone (0-based): ");
    
    if (system->registerVehicle(licensePlate, preferredZone)) {
        std::cout << "Vehicle '" << licensePlate << "' registered successfully.\n";
    } else {
        std::cout << "Failed to register vehicle. Check zone and system capacity.\n";
    }
}

void requestParking(ParkingSystem* system) {
    if (!system) {
        std::cout << "Error: System not initialized.\n";
        return;
    }
    
    std::cout << "\n--- Request Parking ---\n";
    char licensePlate[50];
    readString("Enter vehicle license plate: ", licensePlate, sizeof(licensePlate));
    
    if (system->requestParking(licensePlate)) {
        std::cout << "Parking request created for '" << licensePlate << "'.\n";
        system->displayRequestStatus(licensePlate);
    } else {
        std::cout << "Failed to create parking request.\n";
    }
}

void allocateParking(ParkingSystem* system) {
    if (!system) {
        std::cout << "Error: System not initialized.\n";
        return;
    }
    
    std::cout << "\n--- Allocate Parking (automatic) ---\n";
    std::cout << "Allocation happens automatically when you request parking.\n";
    std::cout << "View 'Request Status' to see allocation details.\n";
}

void occupySlot(ParkingSystem* system) {
    if (!system) {
        std::cout << "Error: System not initialized.\n";
        return;
    }
    
    std::cout << "\n--- Occupy Slot ---\n";
    char licensePlate[50];
    readString("Enter vehicle license plate: ", licensePlate, sizeof(licensePlate));
    
    if (system->occupySlot(licensePlate)) {
        std::cout << "Slot occupied for '" << licensePlate << "'.\n";
        system->displayRequestStatus(licensePlate);
    } else {
        std::cout << "Failed to occupy slot.\n";
    }
}

void releaseSlot(ParkingSystem* system) {
    if (!system) {
        std::cout << "Error: System not initialized.\n";
        return;
    }
    
    std::cout << "\n--- Release Slot ---\n";
    char licensePlate[50];
    readString("Enter vehicle license plate: ", licensePlate, sizeof(licensePlate));
    
    if (system->releaseSlot(licensePlate)) {
        std::cout << "Slot released for '" << licensePlate << "'.\n";
        system->displayRequestStatus(licensePlate);
    } else {
        std::cout << "Failed to release slot.\n";
    }
}

void cancelRequest(ParkingSystem* system) {
    if (!system) {
        std::cout << "Error: System not initialized.\n";
        return;
    }
    
    std::cout << "\n--- Cancel Request ---\n";
    char licensePlate[50];
    readString("Enter vehicle license plate: ", licensePlate, sizeof(licensePlate));
    
    if (system->cancelRequest(licensePlate)) {
        std::cout << "Request cancelled for '" << licensePlate << "'.\n";
        system->displayRequestStatus(licensePlate);
    } else {
        std::cout << "Failed to cancel request.\n";
    }
}

void rollbackAllocations(ParkingSystem* system) {
    if (!system) {
        std::cout << "Error: System not initialized.\n";
        return;
    }
    
    std::cout << "\n--- Rollback Allocations ---\n";
    int k = readInt("Enter number of allocations to rollback (K): ");
    
    if (k <= 0) {
        std::cout << "Invalid number. Must be positive.\n";
        return;
    }
    
    int rolledBack = system->undoLastNAllocations(k);
    std::cout << "Successfully rolled back " << rolledBack << " allocations.\n";
}

void viewSystemStatus(ParkingSystem* system) {
    if (!system) {
        std::cout << "Error: System not initialized.\n";
        return;
    }
    
    std::cout << "\n--- System Status ---\n";
    system->displaySystemStatus();
}

void viewAllZones(ParkingSystem* system) {
    if (!system) {
        std::cout << "Error: System not initialized.\n";
        return;
    }
    
    std::cout << "\n--- All Zones Status ---\n";
    system->displayAllZones();
}

void viewAllRequests(ParkingSystem* system) {
    if (!system) {
        std::cout << "Error: System not initialized.\n";
        return;
    }
    
    std::cout << "\n--- All Requests ---\n";
    system->displayAllRequests();
}

void viewAnalytics(ParkingSystem* system) {
    if (!system) {
        std::cout << "Error: System not initialized.\n";
        return;
    }
    
    std::cout << "\n--- Analytics Report ---\n";
    system->generateReport();
}

int main() {
    clearScreen();
    printHeader();
    
    ParkingSystem* system = nullptr;
    int choice = 0;
    
    std::cout << "Welcome to Smart Parking Allocation System!\n";
    std::cout << "This is a menu-driven interface for the parking system.\n";
    
    while (true) {
        printMenu();
        std::cin >> choice;
        
        switch (choice) {
            case 1:
                setupSystem(system);
                break;
            case 2:
                registerVehicle(system);
                break;
            case 3:
                requestParking(system);
                break;
            case 4:
                allocateParking(system);
                break;
            case 5:
                occupySlot(system);
                break;
            case 6:
                releaseSlot(system);
                break;
            case 7:
                cancelRequest(system);
                break;
            case 8:
                rollbackAllocations(system);
                break;
            case 9:
                viewSystemStatus(system);
                break;
            case 10:
                viewAllZones(system);
                break;
            case 11:
                viewAllRequests(system);
                break;
            case 12:
                viewAnalytics(system);
                break;
            case 13:
                std::cout << "\nThank you for using Smart Parking System!\n";
                std::cout << "Exiting...\n";
                if (system) delete system;
                return 0;
            default:
                std::cout << "Invalid choice. Please enter 1-13.\n";
        }
    }
    
    return 0;
}

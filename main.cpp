#include <iostream>
#include "ParkingSystem.h"

using namespace std;

void runTestCases(ParkingSystem& system) {
    cout << "\n========== TEST CASE 1: Basic Zone Setup and Vehicle Registration ==========" << endl;
    system.setupZone(0, 2, 5);
    system.setupZone(1, 2, 5);
    system.setupZone(2, 2, 5);
    system.addZoneNeighbor(0, 1);
    system.addZoneNeighbor(1, 0);
    system.addZoneNeighbor(1, 2);
    system.addZoneNeighbor(2, 1);
    
    system.registerVehicle(101, 0);
    system.registerVehicle(102, 1);
    system.registerVehicle(103, 2);
    cout << "Setup complete: 3 zones with 2 areas (5 slots each), 3 vehicles registered" << endl;

    cout << "\n========== TEST CASE 2: Basic Parking Request Allocation ==========" << endl;
    bool req1 = system.requestParking(101, 0, 100);
    cout << "Vehicle 101 requested parking in Zone 0: " << (req1 ? "SUCCESS" : "FAILED") << endl;
    
    bool req2 = system.requestParking(102, 1, 105);
    cout << "Vehicle 102 requested parking in Zone 1: " << (req2 ? "SUCCESS" : "FAILED") << endl;

    cout << "\n========== TEST CASE 3: State Transitions ==========" << endl;
    bool transition1 = system.transitionRequest(101, RequestState::OCCUPIED, 150);
    cout << "Vehicle 101 transitioned to OCCUPIED: " << (transition1 ? "SUCCESS" : "FAILED") << endl;
    
    bool transition2 = system.transitionRequest(102, RequestState::OCCUPIED, 155);
    cout << "Vehicle 102 transitioned to OCCUPIED: " << (transition2 ? "SUCCESS" : "FAILED") << endl;

    cout << "\n========== TEST CASE 4: Cross-Zone Allocation (Penalty) ==========" << endl;
    // Fill Zone 0 completely
    bool fill1 = system.requestParking(201, 0, 200);
    bool fill2 = system.requestParking(202, 0, 205);
    bool fill3 = system.requestParking(203, 0, 210);
    bool fill4 = system.requestParking(204, 0, 215);
    bool fill5 = system.requestParking(205, 0, 220);
    bool fill6 = system.requestParking(206, 0, 225);
    bool fill7 = system.requestParking(207, 0, 230);
    bool fill8 = system.requestParking(208, 0, 235);
    bool fill9 = system.requestParking(209, 0, 240);
    bool fill10 = system.requestParking(210, 0, 245);
    
    cout << "Filled Zone 0 with 10 vehicles" << endl;
    
    // This should allocate from adjacent zone with penalty
    bool crossZone = system.requestParking(211, 0, 250);
    cout << "Vehicle 211 cross-zone allocation: " << (crossZone ? "SUCCESS (with penalty)" : "FAILED") << endl;
    
    ParkingRequest* req = system.getRequest(211);
    if (req != nullptr) {
        cout << "Vehicle 211 allocated in Zone " << req->getAllocatedZoneId() 
             << ", Penalized: " << (req->isPenalized() ? "YES" : "NO") << endl;
    }

    cout << "\n========== TEST CASE 5: State Machine Validation ==========" << endl;
    ParkingRequest* request = system.getRequest(101);
    if (request != nullptr) {
        // Try invalid transition: OCCUPIED -> ALLOCATED (should fail)
        bool invalidTransition = system.transitionRequest(101, RequestState::ALLOCATED, 160);
        cout << "Vehicle 101 invalid transition (OCCUPIED -> ALLOCATED): " << 
             (invalidTransition ? "FAILED (invalid)" : "REJECTED (correct)") << endl;
    }

    cout << "\n========== TEST CASE 6: Request Completion ==========" << endl;
    bool release1 = system.transitionRequest(101, RequestState::RELEASED, 500);
    cout << "Vehicle 101 transitioned to RELEASED: " << (release1 ? "SUCCESS" : "FAILED") << endl;
    
    bool release2 = system.transitionRequest(102, RequestState::RELEASED, 510);
    cout << "Vehicle 102 transitioned to RELEASED: " << (release2 ? "SUCCESS" : "FAILED") << endl;

    cout << "\n========== TEST CASE 7: Parking Cancellation ==========" << endl;
    bool cancel1 = system.cancelParking(201);
    cout << "Vehicle 201 cancellation: " << (cancel1 ? "SUCCESS" : "FAILED") << endl;
    
    ParkingRequest* cancelReq = system.getRequest(201);
    if (cancelReq != nullptr) {
        cout << "Vehicle 201 state after cancellation: " << 
             (cancelReq->getState() == RequestState::CANCELLED ? "CANCELLED" : "OTHER") << endl;
    }

    cout << "\n========== TEST CASE 8: Zone Utilization Analytics ==========" << endl;
    double zone0Util = system.getZoneUtilizationRate(0) * 100;
    double zone1Util = system.getZoneUtilizationRate(1) * 100;
    double zone2Util = system.getZoneUtilizationRate(2) * 100;
    
    cout << "Zone 0 Utilization: " << zone0Util << "%" << endl;
    cout << "Zone 1 Utilization: " << zone1Util << "%" << endl;
    cout << "Zone 2 Utilization: " << zone2Util << "%" << endl;

    cout << "\n========== TEST CASE 9: Request Statistics ==========" << endl;
    int completed = system.getCompletedRequestCount();
    int cancelled = system.getCancelledRequestCount();
    double avgDuration = system.getAverageParkingDuration();
    
    cout << "Completed Requests: " << completed << endl;
    cout << "Cancelled Requests: " << cancelled << endl;
    cout << "Average Parking Duration: " << avgDuration << " time units" << endl;

    cout << "\n========== TEST CASE 10: Peak Usage Detection ==========" << endl;
    int peakZone = system.getPeakUsageZone();
    cout << "Peak Usage Zone: " << peakZone << endl;

    cout << "\n========== FINAL SYSTEM STATUS ==========" << endl;
    system.printSystemStatus();
}

int main() {
    cout << "==================================" << endl;
    cout << "Smart Parking Management System" << endl;
    cout << "DSA Implementation in C++" << endl;
    cout << "==================================" << endl;

    // Create parking system with 3 zones
    ParkingSystem system(3);

    // Run all 10 test cases
    runTestCases(system);

    cout << "\n=== Test Suite Complete ===" << endl;
    cout << "All core DSA concepts demonstrated:" << endl;
    cout << "  - Linked lists for area management" << endl;
    cout << "  - Arrays for zones and slots" << endl;
    cout << "  - Stack for rollback operations" << endl;
    cout << "  - State machine validation" << endl;
    cout << "  - Analytics through history traversal" << endl;

    return 0;
}

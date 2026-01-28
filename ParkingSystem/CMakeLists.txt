cmake_minimum_required(VERSION 3.10)
project(ParkingSystem)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Source files
set(SOURCES
    src/ParkingSlot.cpp
    src/ParkingArea.cpp
    src/Zone.cpp
    src/Vehicle.cpp
    src/ParkingRequest.cpp
    src/AllocationEngine.cpp
    src/RollbackManager.cpp
    src/ParkingSystem.cpp
    src/main.cpp
)

# Header files (for IDE organization)
set(HEADERS
    include/ParkingSlot.h
    include/ParkingArea.h
    include/Zone.h
    include/Vehicle.h
    include/ParkingRequest.h
    include/AllocationEngine.h
    include/RollbackManager.h
    include/ParkingSystem.h
)

# Create executable
add_executable(parking_system ${SOURCES} ${HEADERS})

# Include directories
target_include_directories(parking_system PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

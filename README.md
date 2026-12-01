# CS216L - Airline Reservation & Flight Network

A C++17 Data Structures Lab project implementing an Airline Reservation and Flight Routing system without using STL containers or algorithms.

## Project Structure
- `include/DynArray.h`, `include/MinHeap.h`, `include/FlightNetwork.h` — Graph & Routing (Member A)
- `include/Queue.h`, `include/HashTable.h`, `include/AVLTree.h`, `include/BookingDesk.h` — Passenger & Booking Management (Member B)
- `include/Records.h`, `include/Input.h`, `include/Storage.h`, `include/Generator.h` — Shared Records, Input Validation, Persistence & Dataset Generation (Member C)

## Build & Run
Compile using any C++17 compliant compiler (e.g., `g++` or MSVC)[cite: 2]:

```bash
g++ -std=c++17 -Iinclude main.cpp -o airline_system
./airline_system
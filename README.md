# CS 216L — Airline Reservation & Flight Network (P14)

A C++17 Data Structures Lab semester project implementing an **Airline Reservation and Flight Routing System** from scratch without STL containers or algorithms.

## Group Information (G02)
- **Hassan Riaz (2501290)** — Group Leader
- **Maryam Ramzan (2501269)**
- **Muhammad Sarmad Ayaz (2501341)**

## Project Structure (`AirlineReservation/`)
- `src/main.cpp` — Menu-driven console interface (Options 0–20)
- `include/` — Custom data structures and system modules:
  - `DynArray.h` — Dynamic array with automatic resizing
  - `MinHeap.h` — Binary min-heap for Dijkstra shortest-fare routing
  - `Queue.h` — Linked-list FIFO queue for BFS routing and per-flight waitlists
  - `HashTable.h` — Separate-chaining hash table with prime rehashing (city, flight, seat, booking, and waitlist lookups)
  - `AVLTree.h` — Self-balancing AVL tree storing passengers keyed by passport number
  - `FlightNetwork.h` — Weighted directed graph of cities and flights (BFS fewest stops, Dijkstra cheapest route, DP/Bellman-Ford cheapest route within `K` stops)
  - `BookingDesk.h` — Passenger registry, seat booking, cancellation with automatic waitlist promotion, and seat/waitlist queries
  - `Records.h`, `Input.h`, `Storage.h`, `Generator.h` — Record definitions, input validation, file persistence, and 1,000+ record dataset generator
- `data/` — Persisted `.txt` dataset files (`cities.txt`, `flights.txt`, `passengers.txt`, `bookings.txt`, `waitlists.txt`)

## Build & Run
From the `AirlineReservation` directory, compile with `g++` (C++17):

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/main.cpp -o airline_system
./airline_system
```

On Windows PowerShell/CMD:

```powershell
g++ -std=c++17 -Wall -Wextra -Iinclude src/main.cpp -o airline_system.exe
.\airline_system.exe
```

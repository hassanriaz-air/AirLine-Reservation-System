CS 216L Data Structures Lab Semester Project (BSCS-F-25-B)
Project: P14 - Airline Reservation and Flight Network
Group: G02

Group Members:
1. Hassan Riaz (2501290) - Group Leader
2. Maryam Ramzan (2501269)
3. Muhammad Sarmad Ayaz (2501341)

GitHub Repository:
https://github.com/hassanriaz-air/AirLine-Reservation-System

Folder Structure:
- src/              Source file (main.cpp)
- include/          Custom data structures & system headers (no STL containers/algorithms)
- data/             Saved dataset files (cities.txt, flights.txt, passengers.txt, bookings.txt, waitlists.txt)
- docs/             Project report (Report.pdf) and menu screenshots (screenshots/)
- README.txt        This file

Compile Command (from project root folder containing src/, include/, data/):
g++ -std=c++17 -Wall -Wextra -Iinclude src/main.cpp -o airline_system

Run Steps:
- On Windows (PowerShell / CMD):
  g++ -std=c++17 -Wall -Wextra -Iinclude src/main.cpp -o airline_system.exe
  .\airline_system.exe

- On Linux / macOS:
  g++ -std=c++17 -Wall -Wextra -Iinclude src/main.cpp -o airline_system
  ./airline_system

Usage Notes:
- On startup, the program automatically loads data from the "data/" folder (or "../data/" if run from src/).
- Use menu options 1-20 to manage cities, flights, routes (fewest stops, cheapest, cheapest within K stops),
  passengers (AVL tree keyed by passport number), seat bookings & lookups (hash table), waitlists (FIFO queue),
  and dataset generation (Option 17 generates 60 cities, 400 flights, 1,200 passengers, and 6,000+ bookings).
- Data is automatically saved to the active data folder after modifications and upon exiting (Option 0).

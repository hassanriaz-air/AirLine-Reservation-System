// main.cpp - Console interface for the Airline Reservation System
#include <iostream>
#include <string>
#include "../include/Records.h"
#include "../include/FlightNetwork.h"
#include "../include/BookingDesk.h"
#include "../include/Input.h"
#include "../include/Storage.h"
#include "../include/Generator.h"

using namespace std;

static void printMenu() {
    cout << "\n========================================\n"
        << "       AIRLINE RESERVATION SYSTEM       \n"
        << "========================================\n"
        << " 1. Add City\n"
        << " 2. List Cities\n"
        << " 3. Add Flight\n"
        << " 4. List All Flights\n"
        << " 5. Flights From a City\n"
        << " 6. Find Route (Fewest Stops)\n"
        << " 7. Find Route (Cheapest)\n"
        << " 8. Find Route (Cheapest Within K Stops)\n"
        << " 9. Register Passenger\n"
        << "10. Search Passenger\n"
        << "11. List Passengers\n"
        << "12. Remove Passenger\n"
        << "13. Book Seat\n"
        << "14. Cancel Booking\n"
        << "15. Leave Waitlist\n"
        << "16. Check Booking / Seat Info\n"
        << "17. Generate Sample Dataset\n"
        << "18. Save Data to Folder\n"
        << "19. Load Data from Folder\n"
        << "20. View Flight Waitlist\n"
        << " 0. Exit\n"
        << "========================================\n";
}

static bool readCityPair(FlightNetwork& net, int& src, int& dst) {
    string fromName = Input::readLine("From city: ");
    if (cin.eof()) return false;
    string toName = Input::readLine("To city: ");
    if (cin.eof()) return false;

    src = net.cityIndex(fromName);
    dst = net.cityIndex(toName);

    if (src < 0) {
        cout << "City not found: " << fromName << "\n";
        return false;
    }
    if (dst < 0) {
        cout << "City not found: " << toName << "\n";
        return false;
    }
    return true;
}

int main() {
    FlightNetwork net;
    BookingDesk desk(net);

    string dataDir = "data";
    if (!Storage::loadAll(dataDir, net, desk)) {
        if (Storage::loadAll("../data", net, desk)) {
            dataDir = "../data";
        }
    }
    cout << "Loaded: " << net.cityCount() << " cities, "
        << net.flightCount() << " flights, "
        << desk.passengerCount() << " passengers.\n";

    while (true) {
        printMenu();
        int choice = Input::readInt("Choose an option (0-20): ", 0, 20);
        if (cin.eof() || choice == 0) {
            Storage::saveAll(dataDir, net, desk);
            cout << "Goodbye.\n";
            break;
        }

        switch (choice) {
        case 1: {
            string name = Input::readLine("City name: ");
            if (cin.eof()) break;
            if (net.addCity(name))
                cout << "City added.\n";
            else
                cout << "Failed to add city (duplicate or invalid characters).\n";
            break;
        }

        case 2: {
            int n = net.cityCount();
            cout << "\nCities (" << n << "):\n";
            if (n == 0) {
                cout << "No cities added.\n";
            }
            else {
                for (int i = 0; i < n; i++)
                    cout << i << ". " << net.cityName(i) << "\n";
            }
            break;
        }

        case 3: {
            if (net.cityCount() < 2) {
                cout << "Add at least 2 cities first.\n";
                break;
            }
            string no = Input::readKey("Flight number (e.g. PK-301): ");
            if (cin.eof()) break;

            int from = -1, to = -1;
            if (!readCityPair(net, from, to)) break;

            int fare = Input::readInt("Fare (>= 0): ", 0, 10000000);
            if (cin.eof()) break;
            int dur = Input::readInt("Duration in minutes (> 0): ", 1, 100000);
            if (cin.eof()) break;
            int cap = Input::readInt("Seat capacity (> 0): ", 1, 2000);
            if (cin.eof()) break;

            if (net.addFlight(no, from, to, fare, dur, cap))
                cout << "Flight added.\n";
            else
                cout << "Failed to add flight (duplicate number, same cities, or invalid values).\n";
            break;
        }

        case 4: {
            int n = net.flightCount();
            cout << "\nFlights (" << n << "):\n";
            if (n == 0) {
                cout << "No flights available.\n";
            }
            else {
                const int pageSize = 20;
                for (int i = 0; i < n; i++) {
                    Flight* f = net.flightAt(i);
                    if (f == nullptr) continue;
                    cout << f->flightNo << " | "
                        << net.cityName(f->fromCity) << " -> " << net.cityName(f->toCity)
                        << " | Fare: " << f->price
                        << " | Duration: " << f->duration << "m"
                        << " | Seats: " << f->bookedCount << "/" << f->capacity
                        << " | Waitlist: " << desk.waitlistSize(f->flightNo) << "\n";
                    if ((i + 1) % pageSize == 0 && (i + 1) < n) {
                        if (!Input::promptNextPage(i + 1, n))
                            break;
                    }
                }
            }
            break;
        }

        case 5: {
            string name = Input::readLine("City name: ");
            if (cin.eof()) break;
            int idx = net.cityIndex(name);
            if (idx < 0)
                cout << "City not found.\n";
            else
                net.printFlightsFrom(idx);
            break;
        }

        case 6: {
            int src = -1, dst = -1;
            if (readCityPair(net, src, dst))
                net.fewestStops(src, dst);
            break;
        }

        case 7: {
            int src = -1, dst = -1;
            if (readCityPair(net, src, dst))
                net.cheapestRoute(src, dst);
            break;
        }

        case 8: {
            int src = -1, dst = -1;
            if (!readCityPair(net, src, dst)) break;
            int k = Input::readInt("Max stops K (>= 0): ", 0, 1000);
            if (cin.eof()) break;
            net.cheapestWithinK(src, dst, k);
            break;
        }

        case 9: {
            string id = Input::readKey("Passenger ID (e.g. P101): ");
            if (cin.eof()) break;
            string name = Input::readLine("Full name: ");
            if (cin.eof()) break;
            string passport = Input::readKey("Passport (e.g. AB100000): ");
            if (cin.eof()) break;
            string phone = Input::readLine("Phone: ");
            if (cin.eof()) break;

            if (desk.registerPassenger(Passenger(id, name, passport, phone)))
                cout << "Passenger registered.\n";
            else
                cout << "Failed to register (duplicate passport or invalid character).\n";
            break;
        }

        case 10: {
            string id = Input::readKey("Passport number: ");
            if (cin.eof()) break;
            Passenger* p = desk.searchPassenger(id);
            if (p == nullptr)
                cout << "Passenger not found.\n";
            else
                cout << p->id << " | " << p->name << " | "
                << p->passport << " | " << p->phone << "\n";
            break;
        }

        case 11:
            desk.listPassengers();
            break;

        case 12: {
            string id = Input::readKey("Passport number to remove: ");
            if (cin.eof()) break;
            if (desk.removePassenger(id))
                cout << "Passenger removed.\n";
            else
                cout << "Cannot remove (not found, or still has active bookings/waitlist entries).\n";
            break;
        }

        case 13: {
            string flightNo = Input::readKey("Flight number: ");
            if (cin.eof()) break;
            string id = Input::readKey("Passport number: ");
            if (cin.eof()) break;

            int seat = -1;
            BookingDesk::BookResult res = desk.bookSeat(flightNo, id, seat);
            switch (res) {
            case BookingDesk::BOOK_CONFIRMED:
                cout << "Booking confirmed! Seat #" << seat << "\n";
                break;
            case BookingDesk::BOOK_WAITLISTED:
                cout << "Flight full. Added to waitlist.\n";
                break;
            case BookingDesk::BOOK_NO_FLIGHT:
                cout << "Flight not found.\n";
                break;
            case BookingDesk::BOOK_NO_PASSENGER:
                cout << "Passenger not found.\n";
                break;
            case BookingDesk::BOOK_ALREADY_BOOKED:
                cout << "Passenger is already booked on this flight.\n";
                break;
            case BookingDesk::BOOK_ALREADY_WAITING:
                cout << "Passenger is already on this flight's waitlist.\n";
                break;
            }
            break;
        }

        case 14: {
            string flightNo = Input::readKey("Flight number: ");
            if (cin.eof()) break;
            string id = Input::readKey("Passport number: ");
            if (cin.eof()) break;

            string promotedId;
            int promotedSeat = -1;
            if (desk.cancelBooking(flightNo, id, promotedId, promotedSeat)) {
                cout << "Booking cancelled.\n";
                if (!promotedId.empty()) {
                    cout << "Promoted from waitlist: " << promotedId
                        << " -> Seat #" << promotedSeat << "\n";
                }
            }
            else {
                cout << "No matching booking found.\n";
            }
            break;
        }

        case 15: {
            string flightNo = Input::readKey("Flight number: ");
            if (cin.eof()) break;
            string id = Input::readKey("Passport number: ");
            if (cin.eof()) break;

            if (desk.leaveWaitlist(flightNo, id))
                cout << "Removed from waitlist.\n";
            else
                cout << "Passenger was not on that flight's waitlist.\n";
            break;
        }

        case 16: {
            string flightNo = Input::readKey("Flight number: ");
            if (cin.eof()) break;
            Flight* f = net.findFlight(flightNo);
            if (f == nullptr) {
                cout << "Flight not found.\n";
                break;
            }

            cout << "1. Lookup by Passport number\n"
                << "2. Lookup by Seat number\n";
            int mode = Input::readInt("Choose lookup type (1-2): ", 1, 2);
            if (cin.eof()) break;

            if (mode == 1) {
                string id = Input::readKey("Passport number: ");
                if (cin.eof()) break;

                int seat = desk.seatOf(flightNo, id);
                if (seat > 0) {
                    cout << "Confirmed on seat #" << seat << "\n";
                }
                else {
                    cout << "No confirmed seat for " << id << " on " << f->flightNo << ".\n";
                }
            }
            else {
                int seatNo = Input::readInt("Seat number (1-" + to_string(f->capacity) + "): ", 1, f->capacity);
                if (cin.eof()) break;

                string owner = desk.seatOwner(flightNo, seatNo);
                if (owner.empty()) {
                    cout << "Seat #" << seatNo << " on " << f->flightNo << " is currently available.\n";
                }
                else {
                    cout << "Seat #" << seatNo << " on " << f->flightNo << " is booked by: " << owner;
                    Passenger* p = desk.searchPassenger(owner);
                    if (p != nullptr) {
                        cout << " (" << p->name << ", ID: " << p->id << ")";
                    }
                    cout << "\n";
                }
            }

            cout << "Flight occupancy: " << f->bookedCount << "/" << f->capacity
                << " | Waitlist size: " << desk.waitlistSize(flightNo) << "\n";
            break;
        }

        case 17: {
            int seed = Input::readInt("Random seed (0-999999, e.g. 42): ", 0, 999999);
            if (cin.eof()) break;
            desk.clear();
            net.clear();
            Generator::generateDataset(net, desk, static_cast<unsigned int>(seed));
            cout << "Dataset generated: " << net.cityCount() << " cities, "
                << net.flightCount() << " flights, "
                << desk.passengerCount() << " passengers.\n";
            break;
        }

        case 18: {
            string dir = Input::readLine("Folder path to save into (must already exist): ");
            if (cin.eof()) break;
            if (Storage::saveAll(dir, net, desk))
                cout << "All data saved to " << dir << ".\n";
            else
                cout << "Save failed. Make sure the folder exists and is writable.\n";
            break;
        }

        case 19: {
            string dir = Input::readLine("Folder path to load from: ");
            if (cin.eof()) break;
            if (Storage::loadAll(dir, net, desk)) {
                dataDir = dir;
                cout << "Data loaded: " << net.cityCount() << " cities, "
                    << net.flightCount() << " flights, "
                    << desk.passengerCount() << " passengers.\n"
                    << "Active save folder updated to: " << dataDir << "\n";
            }
            else {
                cout << "Load failed. Make sure all 5 .txt files exist in " << dir << ".\n";
            }
            break;
        }

        case 20: {
            string flightNo = Input::readKey("Flight number: ");
            if (cin.eof()) break;
            desk.printWaitlist(flightNo);
            break;
        }
        }

        if (choice == 1 || choice == 3 || choice == 9 || choice == 12 ||
            choice == 13 || choice == 14 || choice == 15 || choice == 17) {
            Storage::saveAll(dataDir, net, desk);
        }
    }

    return 0;
}
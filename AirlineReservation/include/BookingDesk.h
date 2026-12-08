// BookingDesk.h - passengers, seat booking, cancellation and waitlists
#pragma once

#include <iostream>
#include <string>
#include "Records.h"
#include "DynArray.h"
#include "Queue.h"
#include "HashTable.h"
#include "AVLTree.h"
#include "FlightNetwork.h"
#include "Input.h"

using namespace std;

class BookingDesk {
public:
    enum BookResult {
        BOOK_CONFIRMED,
        BOOK_WAITLISTED,
        BOOK_NO_FLIGHT,
        BOOK_NO_PASSENGER,
        BOOK_ALREADY_BOOKED,
        BOOK_ALREADY_WAITING
    };

private:
    struct WaitList {
        string flightNo;
        Queue<string> line;
        WaitList(const string& f) : flightNo(f) {}
    };

    FlightNetwork& net;

    AVLTree<Passenger> passengers;
    HashTable<string> seatToPassenger{ 8009 };
    HashTable<int> passengerSeat{ 8009 };
    HashTable<WaitList*> waitlistByFlight{ 1009 };
    DynArray<WaitList*> waitlists;

    bool hasText(const string& s) const {
        for (int i = 0; i < (int)s.length(); i++) {
            if (s[i] != ' ' && s[i] != '\t')
                return true;
        }
        return false;
    }

    string seatKey(const string& flightNo, int seat) const {
        return flightNo + "#" + to_string(seat);
    }

    string bookingKey(const string& flightNo, const string& id) const {
        return flightNo + "#" + id;
    }

    bool validField(const string& s) const {
        for (int i = 0; i < (int)s.length(); i++) {
            if (s[i] == '|' || s[i] == '#' || s[i] == '\n' || s[i] == '\r')
                return false;
        }
        return true;
    }

    WaitList* getWaitlist(const string& flightNo, bool create) {
        WaitList** found = waitlistByFlight.find(flightNo);
        if (found != nullptr)
            return *found;

        if (!create)
            return nullptr;

        WaitList* w = new WaitList(flightNo);
        waitlists.push(w);
        waitlistByFlight.insert(flightNo, w);
        return w;
    }

    int lowestFreeSeat(Flight* f) {
        for (int s = 1; s <= f->capacity; s++) {
            if (seatToPassenger.find(seatKey(f->flightNo, s)) == nullptr)
                return s;
        }
        return -1;
    }

    void placeSeat(Flight* f, const string& id, int seat) {
        seatToPassenger.insert(seatKey(f->flightNo, seat), id);
        passengerSeat.insert(bookingKey(f->flightNo, id), seat);
        f->bookedCount++;
    }

    void freeSeat(Flight* f, const string& id, int seat) {
        seatToPassenger.remove(seatKey(f->flightNo, seat));
        passengerSeat.remove(bookingKey(f->flightNo, id));
        f->bookedCount--;
    }

    string promoteFromWaitlist(Flight* f, int& seatOut) {
        seatOut = -1;

        WaitList* w = getWaitlist(f->flightNo, false);
        if (w == nullptr)
            return "";

        while (!w->line.isEmpty()) {
            int seat = lowestFreeSeat(f);
            if (seat < 0)
                return "";

            string id = w->line.dequeue();

            if (passengers.find(id) == nullptr)
                continue;
            if (passengerSeat.find(bookingKey(f->flightNo, id)) != nullptr)
                continue;

            placeSeat(f, id, seat);
            seatOut = seat;
            return id;
        }

        return "";
    }

    static void printPassenger(const string&, const Passenger& p) {
        cout << p.id << " | " << p.name << " | "
            << p.passport << " | " << p.phone << "\n";
    }


public:
    explicit BookingDesk(FlightNetwork& network) : net(network) {}

    BookingDesk(const BookingDesk&) = delete;
    BookingDesk& operator=(const BookingDesk&) = delete;

    ~BookingDesk() {
        for (int i = 0; i < waitlists.size(); i++)
            delete waitlists[i];
    }

    void clear() {
        for (int i = 0; i < waitlists.size(); i++)
            delete waitlists[i];
        waitlists.clear();
        waitlistByFlight.clear();
        seatToPassenger.clear();
        passengerSeat.clear();
        passengers.clear();
    }

    bool registerPassenger(const Passenger& p) {
        if (!hasText(p.id) || !hasText(p.name) ||
            !hasText(p.passport) || !hasText(p.phone))
            return false;

        if (!validField(p.id) || !validField(p.name) ||
            !validField(p.passport) || !validField(p.phone))
            return false;

        return passengers.insert(p.passport, p);
    }

    Passenger* searchPassenger(const string& id) {
        return passengers.find(id);
    }

    int passengerCount() const {
        return passengers.size();
    }

    bool hasReservations(const string& id) {
        for (int i = 0; i < net.flightCount(); i++) {
            Flight* f = net.flightAt(i);
            if (f == nullptr)
                continue;

            if (passengerSeat.find(bookingKey(f->flightNo, id)) != nullptr)
                return true;

            WaitList* w = getWaitlist(f->flightNo, false);
            if (w != nullptr && w->line.contains(id))
                return true;
        }
        return false;
    }

    // Refuses if the passenger still has a booking or waitlist entry.
    bool removePassenger(const string& id) {
        if (passengers.find(id) == nullptr)
            return false;

        if (hasReservations(id))
            return false;

        return passengers.remove(id);
    }

    void listPassengers(int pageSize = 20) const {
        int total = passengers.size();
        cout << "\nPassengers (" << total << "):\n";

        if (total == 0) {
            cout << "No passengers registered.\n";
            return;
        }

        DynArray<const Passenger*> list;
        passengers.inOrder([&](const string&, const Passenger& p) {
            list.push(&p);
        });

        cout << "ID | Name | Passport | Phone\n";
        for (int i = 0; i < list.size(); i++) {
            printPassenger("", *list[i]);
            if (pageSize > 0 && (i + 1) % pageSize == 0 && (i + 1) < list.size()) {
                if (!Input::promptNextPage(i + 1, list.size()))
                    break;
            }
        }
    }

    BookResult bookSeat(const string& flightNo, const string& id, int& seat) {
        seat = -1;

        Flight* f = net.findFlight(flightNo);
        if (f == nullptr)
            return BOOK_NO_FLIGHT;

        if (passengers.find(id) == nullptr)
            return BOOK_NO_PASSENGER;

        if (passengerSeat.find(bookingKey(f->flightNo, id)) != nullptr)
            return BOOK_ALREADY_BOOKED;

        WaitList* w = getWaitlist(f->flightNo, false);
        if (w != nullptr && w->line.contains(id))
            return BOOK_ALREADY_WAITING;

        int s = lowestFreeSeat(f);
        if (s > 0) {
            placeSeat(f, id, s);
            seat = s;
            return BOOK_CONFIRMED;
        }

        getWaitlist(f->flightNo, true)->line.enqueue(id);
        return BOOK_WAITLISTED;
    }

    // Frees the seat and confirms the first valid waitlisted passenger, if any.
    bool cancelBooking(const string& flightNo, const string& id,
        string& promotedId, int& promotedSeat) {
        promotedId = "";
        promotedSeat = -1;

        Flight* f = net.findFlight(flightNo);
        if (f == nullptr)
            return false;

        int* stored = passengerSeat.find(bookingKey(f->flightNo, id));
        if (stored == nullptr)
            return false;

        int seat = *stored;
        freeSeat(f, id, seat);

        promotedId = promoteFromWaitlist(f, promotedSeat);
        return true;
    }

    bool cancelBooking(const string& flightNo, const string& id) {
        string promotedId;
        int promotedSeat;
        return cancelBooking(flightNo, id, promotedId, promotedSeat);
    }

    bool leaveWaitlist(const string& flightNo, const string& id) {
        Flight* f = net.findFlight(flightNo);
        if (f == nullptr)
            return false;

        WaitList* w = getWaitlist(f->flightNo, false);
        if (w == nullptr)
            return false;

        return w->line.removeValue(id);
    }

    string seatOwner(const string& flightNo, int seat) {
        Flight* f = net.findFlight(flightNo);
        if (f == nullptr)
            return "";

        string* owner = seatToPassenger.find(seatKey(f->flightNo, seat));
        return (owner == nullptr) ? "" : *owner;
    }

    int seatOf(const string& flightNo, const string& id) {
        Flight* f = net.findFlight(flightNo);
        if (f == nullptr)
            return -1;

        int* seat = passengerSeat.find(bookingKey(f->flightNo, id));
        return (seat == nullptr) ? -1 : *seat;
    }

    int waitlistSize(const string& flightNo) {
        Flight* f = net.findFlight(flightNo);
        if (f == nullptr)
            return 0;

        WaitList* w = getWaitlist(f->flightNo, false);
        return (w == nullptr) ? 0 : w->line.size();
    }

    void printWaitlist(const string& flightNo) {
        Flight* f = net.findFlight(flightNo);
        if (f == nullptr) {
            cout << "Flight not found.\n";
            return;
        }

        WaitList* w = getWaitlist(f->flightNo, false);
        if (w == nullptr || w->line.isEmpty()) {
            cout << "Waitlist is empty for " << f->flightNo << ".\n";
            return;
        }

        int n = w->line.size();
        cout << "\nWaitlist for " << f->flightNo << " (" << n << " waiting, FIFO order):\n";
        for (int k = 0; k < n; k++) {
            string key = w->line.dequeue();
            Passenger* p = passengers.find(key);
            cout << (k + 1) << ". " << key;
            if (p != nullptr)
                cout << " | " << p->name << " | ID: " << p->id;
            cout << "\n";
            w->line.enqueue(key);
        }
    }

    bool restoreSeat(const string& flightNo, const string& id, int seat) {
        Flight* f = net.findFlight(flightNo);
        if (f == nullptr)
            return false;

        if (passengers.find(id) == nullptr)
            return false;

        if (seat < 1 || seat > f->capacity)
            return false;

        if (seatToPassenger.find(seatKey(f->flightNo, seat)) != nullptr)
            return false;

        if (passengerSeat.find(bookingKey(f->flightNo, id)) != nullptr)
            return false;

        placeSeat(f, id, seat);
        return true;
    }

    bool enqueueWaitlist(const string& flightNo, const string& id) {
        Flight* f = net.findFlight(flightNo);
        if (f == nullptr)
            return false;

        if (passengers.find(id) == nullptr)
            return false;

        if (passengerSeat.find(bookingKey(f->flightNo, id)) != nullptr)
            return false;

        WaitList* w = getWaitlist(f->flightNo, true);
        if (w->line.contains(id))
            return false;

        w->line.enqueue(id);
        return true;
    }

    void exportPassengers(ostream& out) {
        passengers.inOrder([&](const string&, const Passenger& p) {
            out << p.id << "|" << p.name << "|"
                << p.passport << "|" << p.phone << "\n";
            });
    }

    void exportBookings(ostream& out) {
        for (int i = 0; i < net.flightCount(); i++) {
            Flight* f = net.flightAt(i);
            if (f == nullptr)
                continue;

            for (int s = 1; s <= f->capacity; s++) {
                string* owner = seatToPassenger.find(seatKey(f->flightNo, s));
                if (owner != nullptr)
                    out << f->flightNo << "|" << *owner << "|" << s << "\n";
            }
        }
    }

    // Queue has no iterator, so rotate through it once; order is preserved.
    void exportWaitlists(ostream& out) {
        for (int i = 0; i < waitlists.size(); i++) {
            WaitList* w = waitlists[i];
            int n = w->line.size();

            for (int k = 0; k < n; k++) {
                string id = w->line.dequeue();
                out << w->flightNo << "|" << id << "\n";
                w->line.enqueue(id);
            }
        }
    }
};
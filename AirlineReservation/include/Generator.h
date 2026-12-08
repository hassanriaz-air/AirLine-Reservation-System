#ifndef GENERATOR_H
#define GENERATOR_H

#include <string>
#include <cstdlib>
#include <ctime>
#include "Records.h"

using namespace std;

class Generator {
public:
    template <typename NetworkT, typename DeskT>
    static void generateDataset(NetworkT& net, DeskT& desk, unsigned int seed = 42) {
        srand(seed);

        const int NUM_CITIES = 60;
        const int NUM_FLIGHTS = 400;
        const int NUM_PASSENGERS = 1200;

        const char* baseCities[20] = {
            "Islamabad", "Lahore", "Karachi", "Peshawar", "Quetta",
            "Multan", "Faisalabad", "Sialkot", "Skardu", "Gilgit",
            "Dubai", "AbuDhabi", "Doha", "Riyadh", "Jeddah",
            "London", "Manchester", "Istanbul", "Toronto", "NewYork"
        };
        for (int i = 0; i < NUM_CITIES; i++) {
            string cityName = string(baseCities[i % 20]) + "_" + to_string(i + 1);
            net.addCity(cityName);
        }

        for (int i = 0; i < NUM_FLIGHTS; i++) {
            string fNo = "PK" + to_string(1000 + i);
            int from = i % NUM_CITIES;
            int to = (i < NUM_CITIES) ? ((i + 1) % NUM_CITIES) : (rand() % NUM_CITIES);
            if (to == from) to = (from + 1) % NUM_CITIES;

            int duration = 60 + (rand() % 600);
            int price = 15000 + (rand() % 185000);
            int capacity = (i < 20) ? 15 : (15 + (rand() % 11));

            net.addFlight(fNo, from, to, price, duration, capacity);
        }

        const char* firstNames[10] = { "Ali", "Sara", "Usman", "Ayesha", "Bilal", "Zainab", "Hamza", "Fatima", "Omar", "Hina" };
        const char* lastNames[10] = { "Khan", "Ahmed", "Malik", "Raza", "Sheikh", "Tariq", "Javed", "Butt", "Chaudhry", "Siddiqui" };

        for (int i = 0; i < NUM_PASSENGERS; i++) {
            string pId = "P" + to_string(10000 + i);
            string name = string(firstNames[i % 10]) + " " + string(lastNames[(i / 10) % 10]);
            string passport = "AB" + to_string(100000 + i);
            string phone = "0300" + to_string(1000000 + i);

            desk.registerPassenger(Passenger(pId, name, passport, phone));
        }

        int pCursor = 0;
        int totalBookings = 0;

        for (int f = 0; f < 20; f++) {
            Flight* fl = net.flightAt(f);
            if (fl == nullptr) continue;
            for (int s = 0; s < fl->capacity; s++) {
                string passport = "AB" + to_string(100000 + (pCursor % NUM_PASSENGERS));
                int seat = -1;
                if (desk.bookSeat(fl->flightNo, passport, seat) == DeskT::BOOK_CONFIRMED) {
                    totalBookings++;
                }
                pCursor++;
            }
            for (int w = 0; w < 4; w++) {
                string passport = "AB" + to_string(100000 + (pCursor % NUM_PASSENGERS));
                int seat = -1;
                desk.bookSeat(fl->flightNo, passport, seat);
                pCursor++;
            }
        }

        const int TARGET_BOOKINGS = 6000;
        int attempts = 0;
        while (totalBookings < TARGET_BOOKINGS && attempts < 20000) {
            int fIdx = 20 + (rand() % (NUM_FLIGHTS - 20));
            Flight* fl = net.flightAt(fIdx);
            if (fl == nullptr) continue;
            string passport = "AB" + to_string(100000 + (pCursor % NUM_PASSENGERS));
            pCursor++;
            attempts++;

            int seat = -1;
            if (desk.bookSeat(fl->flightNo, passport, seat) == DeskT::BOOK_CONFIRMED) {
                totalBookings++;
            }
        }
    }
};

#endif
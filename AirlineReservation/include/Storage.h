#ifndef STORAGE_H
#define STORAGE_H

#include <fstream>
#include <string>
#include <cstdlib>
#include "Records.h"

using namespace std;

class Storage {
private:
    static int splitPipe(const string& line, string parts[], int maxParts) {
        int count = 0;
        size_t start = 0;
        for (size_t i = 0; i <= line.length(); i++) {
            if (i == line.length() || line[i] == '|') {
                if (count < maxParts) {
                    parts[count++] = line.substr(start, i - start);
                }
                else {
                    return -1;
                }
                start = i + 1;
            }
        }
        return count;
    }

    static bool isValidInt(const string& s, int& outVal) {
        if (s.empty()) return false;
        size_t i = 0;
        if (s[0] == '-') {
            if (s.length() == 1) return false;
            i = 1;
        }
        for (; i < s.length(); i++) {
            if (s[i] < '0' || s[i] > '9') return false;
        }
        outVal = atoi(s.c_str());
        return true;
        static bool isValidInt(const string & s, int& outVal) {
            if (s.empty()) return false;
            size_t i = 0;
            bool neg = false;
            if (s[0] == '-') {
                if (s.length() == 1) return false;
                neg = true;
                i = 1;
            }
            long long limit = neg ? 2147483648LL : 2147483647LL;
            long long val = 0;
            for (; i < s.length(); i++) {
                if (s[i] < '0' || s[i] > '9') return false;
                val = val * 10 + (s[i] - '0');
                if (val > limit) return false;
            }
            outVal = neg ? static_cast<int>(-val) : static_cast<int>(val);
            return true;
        }

public:
    template <typename NetworkT, typename DeskT>
    static bool saveAll(const string& dir, NetworkT& net, DeskT& desk) {
        ofstream fCities(dir + "/cities.txt");
        ofstream fFlights(dir + "/flights.txt");
        ofstream fPassengers(dir + "/passengers.txt");
        ofstream fBookings(dir + "/bookings.txt");
        ofstream fWaitlists(dir + "/waitlists.txt");

        if (!fCities || !fFlights || !fPassengers || !fBookings || !fWaitlists) {
            return false;
        }

        for (int i = 0; i < net.cityCount(); i++) {
            fCities << net.cityName(i) << "\n";
        }

        for (int i = 0; i < net.flightCount(); i++) {
            Flight fl = net.flightAt(i);
            fFlights << fl.flightNo << "|" << fl.fromCity << "|" << fl.toCity << "|"
                << fl.duration << "|" << fl.price << "|" << fl.capacity << "\n";
        }

        desk.exportPassengers(fPassengers);
        desk.exportBookings(fBookings);
        desk.exportWaitlists(fWaitlists);

        return fCities.good() && fFlights.good() && fPassengers.good() &&
            fBookings.good() && fWaitlists.good();
    }

    template <typename NetworkT, typename DeskT>
    static bool loadAll(const string& dir, NetworkT& net, DeskT& desk) {
        ifstream fCities(dir + "/cities.txt");
        ifstream fFlights(dir + "/flights.txt");
        ifstream fPassengers(dir + "/passengers.txt");
        ifstream fBookings(dir + "/bookings.txt");
        ifstream fWaitlists(dir + "/waitlists.txt");

        if (!fCities || !fFlights || !fPassengers || !fBookings || !fWaitlists) {
            return false;
        }

        desk.clear();
        net.clear();

        string line;
        string parts[8];

        while (getline(fCities, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (!line.empty()) {
                net.addCity(line);
            }
        }

        while (getline(fFlights, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty()) continue;

            if (splitPipe(line, parts, 6) != 6) continue;
            int from, to, dur, pr, cap;
            if (parts[0].empty() || !isValidInt(parts[1], from) || !isValidInt(parts[2], to) ||
                !isValidInt(parts[3], dur) || !isValidInt(parts[4], pr) || !isValidInt(parts[5], cap)) {
                continue;
            }
            if (from < 0 || from >= net.cityCount() || to < 0 || to >= net.cityCount() || from == to || dur <= 0 || pr < 0 || cap <= 0) {
                continue;
            }
            net.addFlight(Flight(parts[0], from, to, dur, pr, cap));
        }

        while (getline(fPassengers, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty()) continue;

            if (splitPipe(line, parts, 4) != 4) continue;
            if (parts[0].empty() || parts[1].empty()) continue;
            desk.registerPassenger(Passenger(parts[0], parts[1], parts[2], parts[3]));
        }

        while (getline(fBookings, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty()) continue;

            if (splitPipe(line, parts, 3) != 3) continue;
            int seatNo;
            if (parts[0].empty() || parts[1].empty() || !isValidInt(parts[2], seatNo)) continue;
            desk.restoreSeat(parts[0], parts[1], seatNo);
        }

        while (getline(fWaitlists, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty()) continue;

            if (splitPipe(line, parts, 2) != 2) continue;
            if (parts[0].empty() || parts[1].empty()) continue;
            desk.enqueueWaitlist(parts[0], parts[1]);
        }

        return true;
    }
};

#endif
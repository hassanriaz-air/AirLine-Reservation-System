#pragma once
#include <iostream>
#include <string>
#include "Records.h"
#include "DynArray.h"
#include "MinHeap.h"
#include "Queue.h"
#include "HashTable.h"

using namespace std;

class FlightNetwork {
private:
    struct EdgeNode {
        Flight* flight;
        EdgeNode* next;

        EdgeNode(Flight* f, EdgeNode* n = nullptr) {
            flight = f;
            next = n;
        }
    };

    struct City {
        string name;
        EdgeNode* head;

        City() {
            name = "";
            head = nullptr;
        }
    };

    DynArray<City> cities;
    DynArray<Flight*> flights;

    HashTable<int> cityByName{ 503 };
    HashTable<Flight*> flightByNo{ 1009 };

    string normalizeKey(const string& key) const {
        int start = 0;
        int end = (int)key.length() - 1;

        while (start <= end && (key[start] == ' ' || key[start] == '\t'))
            start++;

        while (end >= start && (key[end] == ' ' || key[end] == '\t'))
            end--;

        string result = "";

        for (int i = start; i <= end; i++) {
            char c = key[i];

            if (c >= 'a' && c <= 'z')
                c = c - 32;

            result += c;
        }

        return result;
    }

    bool validCityName(const string& key) const {
        if (key.empty())
            return false;

        for (int i = 0; i < (int)key.length(); i++) {
            unsigned char c = static_cast<unsigned char>(key[i]);
            if (c < 32 || c == 127 || c == '|')
                return false;
        }

        return true;
    }

    bool validKey(const string& key) const {
        if (key.empty())
            return false;

        for (int i = 0; i < (int)key.length(); i++) {
            char c = key[i];

            if (!((c >= 'A' && c <= 'Z') ||
                (c >= '0' && c <= '9') ||
                c == ' ' || c == '-' || c == '_'))
                return false;
        }

        return true;
    }

    void printPath(int src, DynArray<Flight*>& path) {
        int totalFare = 0;
        int totalDuration = 0;

        cout << "\nRoute:\n";

        cout << cityName(src);

        for (int i = path.size() - 1; i >= 0; i--) {
            Flight* f = path[i];

            cout << " --[" << f->flightNo << "]--> "
                << cityName(f->toCity);

            totalFare += f->price;
            totalDuration += f->duration;
        }

        int stops = (path.size() > 0) ? (path.size() - 1) : 0;
        cout << "\nTotal fare: " << totalFare;
        cout << "\nTotal duration: " << totalDuration << " minutes";
        cout << "\nStops: " << stops << "\n";
    }

    void printRoute(int src, int dst, Flight** via) {
        DynArray<Flight*> path;

        int current = dst;
        int steps = 0;

        while (current != src && steps < cities.size()) {
            Flight* f = via[current];

            if (f == nullptr)
                break;

            path.push(f);
            current = f->fromCity;
            steps++;
        }

        if (current != src) {
            cout << "No route found.\n";
            return;
        }

        printPath(src, path);
    }

public:
    FlightNetwork() {}

    FlightNetwork(const FlightNetwork&) = delete;
    FlightNetwork& operator=(const FlightNetwork&) = delete;

    ~FlightNetwork() {
        for (int i = 0; i < cities.size(); i++) {
            EdgeNode* current = cities[i].head;

            while (current != nullptr) {
                EdgeNode* temp = current;
                current = current->next;
                delete temp;
            }
        }

        for (int i = 0; i < flights.size(); i++)
            delete flights[i];
    }

    bool addCity(const string& name) {
        string key = normalizeKey(name);

        if (!validCityName(key))
            return false;

        if (cityByName.find(key) != nullptr)
            return false;

        City newCity;
        newCity.name = key;

        int index = cities.size();
        cities.push(newCity);

        cityByName.insert(key, index);

        return true;
    }

    int cityIndex(const string& name) {
        string key = normalizeKey(name);

        int* index = cityByName.find(key);

        if (index == nullptr)
            return -1;

        return *index;
    }

    string cityName(int i) {
        if (i < 0 || i >= cities.size())
            return "";

        return cities[i].name;
    }

    int cityCount() {
        return cities.size();
    }

    void clear() {
        for (int i = 0; i < cities.size(); i++) {
            EdgeNode* current = cities[i].head;
            while (current != nullptr) {
                EdgeNode* temp = current;
                current = current->next;
                delete temp;
            }
            cities[i].head = nullptr;
        }

        for (int i = 0; i < flights.size(); i++)
            delete flights[i];

        cities.clear();
        flights.clear();
        cityByName.clear();
        flightByNo.clear();
    }

    bool addFlight(const string& no, int from, int to,
        int fare, int duration, int capacity) {
        string key = normalizeKey(no);

        if (!validKey(key))
            return false;

        if (from < 0 || from >= cities.size() ||
            to < 0 || to >= cities.size() || from == to)
            return false;

        if (fare < 0 || duration <= 0 || capacity <= 0)
            return false;

        if (flightByNo.find(key) != nullptr)
            return false;

        Flight* f = new Flight(key, from, to, duration, fare, capacity);

        flights.push(f);
        flightByNo.insert(key, f);

        EdgeNode* newEdge = new EdgeNode(f, cities[from].head);
        cities[from].head = newEdge;

        return true;
    }

    Flight* findFlight(const string& no) {
        string key = normalizeKey(no);

        Flight** f = flightByNo.find(key);

        if (f == nullptr)
            return nullptr;

        return *f;
    }

    int flightCount() {
        return flights.size();
    }

    Flight* flightAt(int i) {
        if (i < 0 || i >= flights.size())
            return nullptr;

        return flights[i];
    }

    void printFlightsFrom(int city) {
        if (city < 0 || city >= cities.size())
            return;

        cout << "\nFlights from " << cityName(city) << ":\n";

        EdgeNode* current = cities[city].head;

        if (current == nullptr) {
            cout << "No outgoing flights.\n";
            return;
        }

        while (current != nullptr) {
            Flight* f = current->flight;

            cout << f->flightNo << " | "
                << cityName(f->fromCity) << " -> "
                << cityName(f->toCity)
                << " | Fare: " << f->price
                << " | Duration: " << f->duration
                << " minutes\n";

            current = current->next;
        }
    }

    void fewestStops(int src, int dst) {
        int n = cities.size();

        if (src < 0 || src >= n || dst < 0 || dst >= n) {
            cout << "No route found.\n";
            return;
        }

        bool* seen = new bool[n];
        Flight** via = new Flight * [n];

        for (int i = 0; i < n; i++) {
            seen[i] = false;
            via[i] = nullptr;
        }

        Queue<int> q;

        seen[src] = true;
        q.enqueue(src);

        while (!q.isEmpty()) {
            int u = q.dequeue();

            if (u == dst)
                break;

            for (EdgeNode* e = cities[u].head;
                e != nullptr; e = e->next) {

                int v = e->flight->toCity;

                if (!seen[v]) {
                    seen[v] = true;
                    via[v] = e->flight;
                    q.enqueue(v);
                }
            }
        }

        if (seen[dst])
            printRoute(src, dst, via);
        else
            cout << "No route found.\n";

        delete[] seen;
        delete[] via;
    }

    void cheapestRoute(int src, int dst) {
        int n = cities.size();

        if (src < 0 || src >= n || dst < 0 || dst >= n) {
            cout << "No route found.\n";
            return;
        }

        int* dist = new int[n];
        Flight** via = new Flight * [n];

        for (int i = 0; i < n; i++) {
            dist[i] = INF;
            via[i] = nullptr;
        }

        MinHeap<HeapItem> heap;

        dist[src] = 0;
        heap.push(HeapItem(src, 0));

        while (!heap.isEmpty()) {
            HeapItem cur = heap.pop();

            if (cur.cost > dist[cur.vertex])
                continue;

            if (cur.vertex == dst)
                break;

            for (EdgeNode* e = cities[cur.vertex].head;
                e != nullptr; e = e->next) {

                Flight* f = e->flight;

                if (cur.cost > INF - f->price)
                    continue;

                int newCost = cur.cost + f->price;

                if (newCost < dist[f->toCity]) {
                    dist[f->toCity] = newCost;
                    via[f->toCity] = f;
                    heap.push(HeapItem(f->toCity, newCost));
                }
            }
        }

        if (dist[dst] != INF)
            printRoute(src, dst, via);
        else
            cout << "No route found.\n";

        delete[] dist;
        delete[] via;
    }

    void cheapestWithinK(int src, int dst, int K) {
        int n = cities.size();

        if (src < 0 || src >= n || dst < 0 || dst >= n || K < 0) {
            cout << "No route found.\n";
            return;
        }

        if (K > n - 1)
            K = n - 1;

        int R = K + 1;

        int* cost = new int[(R + 1) * n];
        Flight** via = new Flight * [(R + 1) * n];

        for (int i = 0; i < (R + 1) * n; i++) {
            cost[i] = INF;
            via[i] = nullptr;
        }

        cost[src] = 0;

        for (int r = 1; r <= R; r++) {
            for (int v = 0; v < n; v++)
                cost[r * n + v] = cost[(r - 1) * n + v];

            for (int i = 0; i < flights.size(); i++) {
                Flight* f = flights[i];

                int before = cost[(r - 1) * n + f->fromCity];

                if (before == INF || before > INF - f->price)
                    continue;

                int newCost = before + f->price;

                if (newCost < cost[r * n + f->toCity]) {
                    cost[r * n + f->toCity] = newCost;
                    via[r * n + f->toCity] = f;
                }
            }
        }

        if (cost[R * n + dst] == INF) {
            cout << "No route found.\n";
        }
        else {
            DynArray<Flight*> path;

            int r = R;
            int v = dst;

            while (v != src && r > 0) {
                Flight* f = via[r * n + v];

                if (f != nullptr) {
                    path.push(f);
                    v = f->fromCity;
                }

                r--;
            }

            if (v == src)
                printPath(src, path);
            else
                cout << "No route found.\n";
        }

        delete[] cost;
        delete[] via;
    }
};

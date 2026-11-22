#ifndef RECORDS_H
#define RECORDS_H

#include <string>

using namespace std;

const int INF = 1000000000;

struct Passenger {
    string id;
    string name;
    string passport;
    string phone;

    Passenger() : id(""), name(""), passport(""), phone("") {}
    Passenger(string i, string n, string p, string ph)
        : id(i), name(n), passport(p), phone(ph) {
    }
};

struct Flight {
    string flightNo;
    int fromCity;
    int toCity;
    int duration;
    int price;
    int capacity;
    int bookedCount;

    Flight() : flightNo(""), fromCity(-1), toCity(-1), duration(0), price(0), capacity(0), bookedCount(0) {}
    Flight(string fn, int from, int to, int dur, int pr, int cap)
        : flightNo(fn), fromCity(from), toCity(to), duration(dur), price(pr), capacity(cap), bookedCount(0) {
    }
};

struct HeapItem {
    int vertex;
    int cost;
    int stops;

    HeapItem() : vertex(-1), cost(INF), stops(0) {}
    HeapItem(int v, int c, int s = 0) : vertex(v), cost(c), stops(s) {}

    bool operator<(const HeapItem& other) const {
        return cost < other.cost;
    }
    bool operator>(const HeapItem& other) const {
        return cost > other.cost;
    }
};

#endif
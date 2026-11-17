//// Test for HashTable. Build from the project folder:
////   g++ -std=c++17 -Wall -Wextra tests/test_hashtable.cpp -o test_hashtable
//#include <iostream>
//#include <string>
//#include "../include/HashTable.h"
//using namespace std;
//
//int failures = 0;
//void check(bool ok, const string& what) {
//    cout << (ok ? "  PASS  " : "  FAIL  ") << what << "\n";
//    if (!ok) failures++;
//}
//
//int main() {
//    cout << "HashTable tests\n";
//
//    // 7 buckets and 100 keys, so collisions are certain
//    HashTable<int> t(7);
//    check(t.size() == 0, "new table is empty");
//
//    bool allInserted = true;
//    for (int i = 0; i < 100; i++)
//        if (!t.insert("KEY" + to_string(i), i * 10)) allInserted = false;
//    check(allInserted, "100 inserts all succeed");
//    check(t.size() == 100, "size is 100");
//
//    bool allFound = true;
//    for (int i = 0; i < 100; i++) {
//        int* v = t.find("KEY" + to_string(i));
//        if (v == nullptr || *v != i * 10) allFound = false;
//    }
//    check(allFound, "every key is found with the right value");
//
//    check(!t.insert("KEY5", 999), "duplicate insert returns false");
//    check(*t.find("KEY5") == 50, "duplicate insert did not change the value");
//    check(t.find("MISSING") == nullptr, "find on a missing key returns nullptr");
//
//    // Remove: head, middle and tail of chains all get exercised with 100 keys in 7 buckets
//    bool allRemoved = true;
//    for (int i = 0; i < 100; i += 2)
//        if (!t.remove("KEY" + to_string(i))) allRemoved = false;
//    check(allRemoved, "removing every second key succeeds");
//    check(t.size() == 50, "size is 50 after removals");
//    check(!t.remove("KEY0"), "removing an already removed key returns false");
//
//    bool correct = true;
//    for (int i = 0; i < 100; i++) {
//        int* v = t.find("KEY" + to_string(i));
//        if (i % 2 == 0 && v != nullptr) correct = false;   // removed
//        if (i % 2 == 1 && (v == nullptr || *v != i * 10)) correct = false;   // kept
//    }
//    check(correct, "removed keys are gone and the others are untouched");
//
//    // Value is changed through the returned pointer
//    *t.find("KEY1") = 1234;
//    check(*t.find("KEY1") == 1234, "find() returns a pointer that can update the value");
//
//    // Seat-key style: string value
//    HashTable<string> seats(20011);
//    check(seats.insert("PK301-12", "AB1000042"), "seat key insert");
//    check(*seats.find("PK301-12") == "AB1000042", "seat key find");
//    check(seats.remove("PK301-12") && seats.find("PK301-12") == nullptr, "seat key remove");
//
//    cout << (failures == 0 ? "ALL PASSED\n" : "SOME FAILED\n");
//    return failures == 0 ? 0 : 1;
//}
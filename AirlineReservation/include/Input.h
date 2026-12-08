#ifndef INPUT_H
#define INPUT_H

#include <iostream>
#include <string>
#include <cstdlib>

using namespace std;

class Input {
public:
    static string trim(const string& s) {
        size_t start = 0;
        while (start < s.length() && (s[start] == ' ' || s[start] == '\t' || s[start] == '\r' || s[start] == '\n')) {
            start++;
        }
        if (start == s.length()) return "";
        size_t end = s.length() - 1;
        while (end > start && (s[end] == ' ' || s[end] == '\t' || s[end] == '\r' || s[end] == '\n')) {
            end--;
        }
        return s.substr(start, end - start + 1);
    }

    static string readLine(const string& prompt) {
        string line;
        while (true) {
            cout << prompt;
            if (!getline(cin, line)) {
                if (cin.eof()) return "";
                cin.clear();
                continue;
            }
            line = trim(line);
            if (!line.empty()) {
                return line;
            }
            cout << "Input cannot be empty. Try again.\n";
        }
    }

    static int readInt(const string& prompt, int minVal = -2147483647 - 1, int maxVal = 2147483647) {
        while (true) {
            string line = readLine(prompt);
            if (line.empty()) return minVal;

            bool valid = true;
            bool neg = false;
            size_t i = 0;
            if (line[0] == '-' || line[0] == '+') {
                neg = (line[0] == '-');
                if (line.length() == 1) valid = false;
                i = 1;
            }

            long long limit = neg ? 2147483648LL : 2147483647LL;
            long long val = 0;
            for (; i < line.length(); i++) {
                if (line[i] < '0' || line[i] > '9') {
                    valid = false;
                    break;
                }
                val = val * 10 + (line[i] - '0');
                if (val > limit) {
                    valid = false;
                    break;
                }
            }

            if (valid) {
                long long signedVal = neg ? -val : val;
                if (signedVal >= minVal && signedVal <= maxVal) {
                    return static_cast<int>(signedVal);
                }
            }
            cout << "Invalid integer (" << minVal << " to " << maxVal << "). Try again.\n";
        }
    }

    static string readKey(const string& prompt) {
        while (true) {
            string key = readLine(prompt);
            if (key.empty()) return "";
            bool valid = true;
            for (size_t i = 0; i < key.length(); i++) {
                char c = key[i];
                bool isAlpha = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
                bool isDigit = (c >= '0' && c <= '9');
                bool isAllowedSymbol = (c == '-' || c == '_');
                if (!isAlpha && !isDigit && !isAllowedSymbol) {
                    valid = false;
                    break;
                }
            }
            if (valid) return key;
            cout << "Invalid key. Use letters, numbers, '-' or '_' only.\n";
        }
    }

    static bool promptNextPage(int shown, int total) {
        cout << "-- Shown " << shown << " of " << total
             << " (Press Enter for next page, 'q' to stop): ";
        string line;
        if (!getline(cin, line)) {
            return false;
        }
        line = trim(line);
        if (!line.empty() && (line[0] == 'q' || line[0] == 'Q')) {
            return false;
        }
        return true;
    }
};

#endif
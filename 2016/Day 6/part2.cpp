#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;

int main() {
    string line;
    const int len_message = 8;//should be line.length(), screw you c++
    string char_readings[len_message] = {"","","","","","","",""};
    ifstream a("input.txt");
    while (getline(a, line)) {
        for (int i=0; i<len_message; i++) {
            char_readings[i] = char_readings[i]+line[i];
        }
    }
    for (string signal: char_readings) {
        string counted;
        int best = 100000000000000000;
        char best_char;
        for (char possible: signal) {
            size_t parse = counted.find(possible);
            if (parse == string::npos) {
                counted = counted + possible;
                int freq = count(signal.begin(), signal.end(), possible);
                if (freq < best) {
                    best = freq;
                    best_char = possible;
                }
            }
        }
        cout << best_char;
    }
}

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
using namespace std;

bool abba(string part) {
    for (int i=0; i<part.length()-3; i++) {
        if (part[i] == part[i+3] && part[i+1] == part[i+2] && part[i] != part[i+1]) {
            return true;
        }
    }
    return false;
}

int main() {
    ifstream a("input.txt");
    string line;
    int ans=0;
    while (getline(a, line)) {
        stringstream ss(line);
        vector<string> parts;
        string part;
        while (getline(ss, part, '[')) {
            parts.push_back(part);
            if (getline(ss, part, ']')){
                parts.push_back(part);
            }
        }
        bool isValid = false;
        for (int i=0; i<parts.size(); i++) {
            if (i%2==1) {
                if (abba(parts[i])) {
                    isValid = false;
                    break;
                }
            }
            if (i%2==0) {
                if (abba(parts[i])) {
                    isValid = true;
                }
            }
        }
        if (isValid) {
            ans++;
        }
    }
    cout << ans;
}
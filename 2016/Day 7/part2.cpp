#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
using namespace std;

vector<string> aba(string part) {
    vector<string> results;
    for (int i=0; i<part.length()-2; i++) {
        if (part[i] == part[i+2] && part[i] != part[i+1]) {
            string x{part[i+1], part[i], part[i+1]};
            results.push_back(x);
        }
    }
    return results;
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
        vector<string> toCheck;
        for (int i=0; i<parts.size(); i+=2) {
            vector<string> thisABA = aba(parts[i]);
            toCheck.insert(toCheck.end(), thisABA.begin(), thisABA.end());
        }
        for (int i=1; i<parts.size(); i+=2) {
            string thisPart = parts[i];
            for (string now: toCheck) {
                for (int j=0; j<thisPart.length()-2; j++) {
                    string x{thisPart[j], thisPart[j+1], thisPart[j+2]};
                    if (x == now) {
                        isValid = true;
                        break;
                    }
                }
                if (isValid) {
                    break;
                }
            }
            if (isValid) {
                break;
            }
        }
        if (isValid) {
            ans++;
        }
    }
    cout << ans;
}
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
using namespace std;

int main() {
    ifstream a("input.txt");
    string line;
    int display[6][50];
    for (int i=0; i<6; i++) {
        for (int j=0; j<50; j++) {
            display[i][j] = 0;
        }
    }
    while (getline(a, line)) {
	    stringstream ss(line);
	    string commandType;
        int details[2];
        ss >> commandType;
        if (commandType == "rect") {
            string x;
            getline(ss, x, 'x');
            details[0] = stoi(x);
            ss >> x;
            details[1] = stoi(x);
            for (int i=0; i<details[1]; i++) {
                for (int j=0; j<details[0]; j++) {
                    display[i][j] = 1;
                }
            }
        }
        if (commandType == "rotate") {
            string x;
            ss >> x;
            string kind = x;
            getline(ss,x,'=');
            ss >> x;
            int position = stoi(x);
            ss >> x; ss >> x;
            int amount = stoi(x);
            if (kind == "column") {
                int prevCol[6];
                for (int i=0; i<6; i++) {
                    prevCol[i] = display[i][position];
                }
                for (int i=0; i<6; i++) {
                    display[(i+amount)%6][position] = prevCol[i];
                }
            }
            else {
                int prevRow[50];
                for (int j=0; j<50; j++) {
                    prevRow[j] = display[position][j];
                }
                for (int j=0; j<50; j++) {
                    display[position][(j+amount)%50] = prevRow[j];
                }
            }
        }
        
    }
    for (int i=0; i<6; i++) {
        for (int j=0; j<50; j++) {
            if (display[i][j]) {
                cout << '#';
            }
            else {
                cout << ' ';
            }
        }
        cout << "\n";
    }
}
#include <iostream>
#include <array>
#include <fstream>
#include <vector>
#include <complex>
#include <string>
using namespace std;

bool inBounds(int keypad[3][3], complex<int> pos) {
    if (pos.real() < 0 || pos.real() > 2 || pos.imag() < 0 || pos.imag() > 2) {
        return false;
    }
    return keypad[pos.imag()][pos.real()] != 0;
}

int main() {
    complex<int> cardinals[4];
    complex<int> x(0,-1);
    cardinals[0] = x;
    x.real(0); x.imag(1);
    cardinals[1] = x;
    x.real(1); x.imag(0);
    cardinals[2] = x;
    x.real(-1); x.imag(0);
    cardinals[3] = x;
    char directions[4] = {'U','D','R','L'};

    int keypad[3][3];
    for (int i=0; i<3; i++) {
        for (int j=0; j<3; j++) {
            keypad[j][i] = 3*j+i+1;
        }
    }
    vector<string> commands;
    string line;
    ifstream a("input.txt");
    while (getline(a, line)) {
        commands.push_back(line);
    }

    complex<int> pos(1,1);
    for (string command: commands) {
        for (char move: command) {
            complex<int> toMove;
            for (int ind=0; ind<4; ind++) {
                if (directions[ind] == move) {
                    toMove = cardinals[ind];
                }
            }
            if (inBounds(keypad, pos+toMove)) {
                pos += toMove;
            }
        }
        cout << keypad[pos.imag()][pos.real()];
    }
}
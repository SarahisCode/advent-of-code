#include <iostream>
#include <array>
#include <fstream>
#include <vector>
#include <complex>
#include <string>
using namespace std;

bool inBounds(char keypad[5][5], complex<int> pos) {
    if (pos.real() < 0 || pos.real() > 4 || pos.imag() < 0 || pos.imag() > 4) {
        return false;
    }
    return keypad[pos.imag()][pos.real()] != '0';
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

    char keypad[5][5];
    ifstream b("keypad2.txt");
    string keypadLine;
    for (int i=0; i<5; i++) {
        getline(b, keypadLine);
        for (int j=0; j<5; j++) {
            keypad[i][j] = keypadLine[j];
        }
    }
    vector<string> commands;
    string line;
    ifstream a("input.txt");
    while (getline(a, line)) {
        commands.push_back(line);
    }

    complex<int> pos(0,2);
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
#include <iostream>
#include <fstream>
#include <complex>
#include <vector>
using namespace std;

complex<int> pos(0,0);
complex<int> dir(0,1);
complex<int> l(0,1);
complex<int> r(0,-1);

int main() {
    string toParse;
    ifstream a("input.txt");
    vector<string> moves;
    string word;
    while (a >> word) {
        moves.push_back(word);
    }
    a.close();
    for (string move: moves) {
        string toFormat = move;
        if (toFormat[toFormat.length()-1] == ',') {
            toFormat.pop_back();
        }
        toFormat = toFormat.substr(1, toFormat.length()-1);
        char turn = move[0];
        int steps = stoi(toFormat);
        if (turn == 'R') {
            dir *= r;
        }
        else {
            dir *= l;
        }
        pos += dir*steps;
    }
    cout << abs(pos.real())+abs(pos.imag()) << "\n";
}
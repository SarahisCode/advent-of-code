#include <iostream>
#include <fstream>
#include <complex>
#include <vector>
using namespace std;

complex<int> pos(0,0);
complex<int> dir(0,1);
complex<int> l(0,1);
complex<int> r(0,-1);
vector<complex<int>> walked;
vector<int> a = {1};


int main() {
    bool done = false;
    string toParse;
    ifstream a("input.txt");
    vector<string> moves;
    string word;
    while (a >> word) {
        moves.push_back(word);
    }
    a.close();
    complex<int> ans;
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
        for (int i=0; i<steps; i++) {
            int cnt = count(walked.begin(), walked.end(), pos + dir * i);
            if (cnt == 1) {
                ans = pos + dir * i;
                done = true;
                break;
            }
            walked.push_back(pos + dir*i);
        }
        if (done) {
            break;
        }
        pos += dir*steps;
        for (complex<int> before: walked) {
            cout << before << ", ";
        }
        cout << pos << "\n";
    }
    cout << ans << "\n" << abs(ans.real())+abs(ans.imag()) << "\n";
}
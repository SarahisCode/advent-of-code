#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
using namespace std;

int main()
{
    ifstream a("input.txt");
    string line;
    vector<string> lines;
    while (getline(a,line)) {
        lines.push_back(line);
    }
    int ans = 0;
    for (string specs: lines) {
        vector<int> tri;
        stringstream ss(specs);
        string cur_num;
        while (ss >> cur_num) {
            tri.push_back(stoi(cur_num));
        }
        if (tri[0] < tri[1]+tri[2] && tri[1] < tri[0]+tri[2] && tri[2] < tri[0]+tri[1]) {
            ans++;
        }
    }
    cout << ans << "\n";
}
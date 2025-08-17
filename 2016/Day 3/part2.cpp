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
    for (int i=0; i<lines.size(); i+=3) {
        vector<int> triangles[3];
        for (int j=i; j<i+3; j++) {
            stringstream ss(lines[j]);
            string cur_num;
            vector<int> cur_interp;
            while (ss >> cur_num) {
                cur_interp.push_back(stoi(cur_num));
            }
            triangles[j-i] = cur_interp;
        }
        for (int k=0; k<3; k++) {
            int a = triangles[0][k]; int b = triangles[1][k]; int c = triangles[2][k];
            if (b+c>a && a+c>b && a+b>c) {
                ans++;
            }
        }
    }
    cout << ans << "\n";
}
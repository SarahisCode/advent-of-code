#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
using namespace std;

int main() {
    ifstream a("input.txt");
    string line;
    vector<string> lines;
    while (getline(a, line)) {
        lines.push_back(line);
    }
    string alphabet = "abcdefghijklmnopqrstuvwxyz";
    int ans = 0;
    for (string room: lines) {
        stringstream ss(room);
        vector<string> stuff;
        string part;
        while (getline(ss, part, '-')) {
            stuff.push_back(part);
        }
        string last = stuff[stuff.size()-1];
        int num = stoi(last.substr(0, 3));
        string written_common = last.substr(4, 5);
        stuff.pop_back();
        string room_text = "";
        for (string part: stuff) {
            room_text = room_text + part;
        }
        int freq[26];
        for (int i=0; i<26; i++) {
            freq[i] = count(room_text.begin(), room_text.end(), alphabet[i]);
        }
        int to_add = 5;
        string common = "";
        while (to_add > 0) {
            int highest_freq = 0;
            for (int val: freq) {
                if (val > highest_freq) {
                    highest_freq = val;
                }
            }
            for (int i=0; i<26; i++) {
                if (freq[i] == highest_freq && to_add > 0) {
                    common = common + alphabet[i];
                    to_add--;
                    freq[i] = -1;
                    break;
                }
            }
            
        }
        if (common == written_common) {
            string actual_room_name = "";
            for (char next: room_text) {
                int value = next - 'a';
                value = (value+num)%26;
                actual_room_name = actual_room_name + alphabet[value];
            }
            if (actual_room_name == "northpoleobjectstorage") {
                cout << num << "\n";
                return 0;
            }
        }
    }
    cout << ans << "\n";
}
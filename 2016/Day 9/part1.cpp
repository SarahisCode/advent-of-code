#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main() {
    ifstream a("input.txt");
    string line;
    int totalLength = 0;
    while (getline(a, line)) {
        int maxPoint = line.length();
        int pointer = 0;
        while (pointer<maxPoint) {
            char startChar = line[pointer];
            if (startChar != '(') {
                totalLength++;
                pointer++;
            }
            else {
                string sRepeatLength; string sRepeatTimes;
                int searchPointer = pointer;
                bool isFirstNumber = true;
                while (line[searchPointer] != ')') {
                    searchPointer++;
                    if (line[searchPointer] == 'x') {
                        isFirstNumber = false;
                    }
                    else {
                        if (isFirstNumber) {
                            sRepeatLength = sRepeatLength + line[searchPointer];
                        }
                        else {
                            sRepeatTimes = sRepeatTimes + line[searchPointer];
                        }
                    }
                }
                int repeatTimes = stoi(sRepeatTimes); 
                int repeatLength = stoi(sRepeatLength);
                totalLength += repeatTimes*repeatLength;
                pointer = searchPointer+1+repeatLength;
            }
        }
        if (pointer != maxPoint) {
            cout << ":(";
            return 0;
        }
    }
    cout << totalLength;
}
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int calculate(string line) {
    long long totalLength = 0;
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
            totalLength = totalLength+repeatTimes*calculate(line.substr(searchPointer+1, repeatLength));
            pointer = searchPointer+1+repeatLength;
        }
        
    }
    if (pointer != maxPoint) {
        cout << pointer << " " << maxPoint << "\n";
    }
    if (totalLength >= 291475725) {
        cout << totalLength << " " << line.length() << "\n";
    }
    return totalLength;
}

int main() {
    ifstream a("input.txt");
    string line;
    long long totalLength = 0;
    while (getline(a, line)) {
        totalLength += calculate(line);
    }
    cout << totalLength;
}
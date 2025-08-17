#include <fstream>
#include <iostream>
#include <string>
using namespace std;


std::string calculateMD5(const std::string& data) {
    unsigned char digest[MD5_DIGEST_LENGTH];
    MD5(reinterpret_cast<const unsigned char*>(data.c_str()), data.length(), digest);

        std::stringstream ss;
        for (int i = 0; i < MD5_DIGEST_LENGTH; ++i) {
            ss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(digest[i]);
        }
        return ss.str();
    }

int main() {
    ifstream a("input.txt");
    string roomID;
    a >> roomID;
    a.close();

}
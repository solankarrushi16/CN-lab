#include <iostream>
#include <string>
using namespace std;

int main() {
    string data, gen;

    cout << "Enter data bits: ";
    cin >> data;

    cout << "Enter generator bits: ";
    cin >> gen;

    int n = gen.size();

    string temp = data + string(n - 1, '0');

    for (int i = 0; i <= data.size() - 1; i++) {
        if (temp[i] == '1') {
            for (int j = 0; j < n; j++) {
                if (temp[i + j] == gen[j])
                    temp[i + j] = '0';
                else
                    temp[i + j] = '1';
            }
        }
    }

    string crc = temp.substr(data.size());
    string transmitted = data + crc;

    cout << "\nCRC remainder = " << crc;
    cout << "\nTransmitted data = " << transmitted;

    string received;

    cout << "\n\nEnter received data: ";
    cin >> received;

    temp = received;

    for (int i = 0; i <= received.size() - n; i++) {
        if (temp[i] == '1') {
            for (int j = 0; j < n; j++) {
                if (temp[i + j] == gen[j])
                    temp[i + j] = '0';
                else
                    temp[i + j] = '1';
            }
        }
    }

    string remainder = temp.substr(received.size() - n + 1);

    cout << "Receiver remainder = " << remainder;

    if (remainder.find('1') == string::npos)
        cout << "\nNo error detected.";
    else
        cout << "\nError detected!";

    return 0;
}
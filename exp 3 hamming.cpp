
#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> h(8, 0);

    cout << "Enter 4 data bits: ";

    cin >> h[3] >> h[5] >> h[6] >> h[7];

    h[1] = h[3] ^ h[5] ^ h[7];
    h[2] = h[3] ^ h[6] ^ h[7];
    h[4] = h[5] ^ h[6] ^ h[7];

    cout << "\nEncoded Hamming Code: ";
    for (int i = 1; i <= 7; i++)
        cout << h[i];

    int pos;

    cout << "\n\nEnter error position (0 for no error): ";
    cin >> pos;

    if (pos >= 1 && pos <= 7)
        h[pos] ^= 1;

    cout << "\nReceived Code: ";
    for (int i = 1; i <= 7; i++)
        cout << h[i];

    int p1 = h[1] ^ h[3] ^ h[5] ^ h[7];
    int p2 = h[2] ^ h[3] ^ h[6] ^ h[7];
    int p3 = h[4] ^ h[5] ^ h[6] ^ h[7];

    int error = p1 + (p2 * 2) + (p3 * 4);

    if (error == 0) {
        cout << "\nNo error detected.";
    } else {
        cout << "\nError detected at position: " << error;
        h[error] ^= 1;
        cout << "\nError corrected successfully.";
    }

    cout << "\nCorrected Code: ";
    for (int i = 1; i <= 7; i++)
        cout << h[i];

    cout << "\nOriginal Data: ";
    cout << h[3] << h[5] << h[6] << h[7];

    return 0;
}

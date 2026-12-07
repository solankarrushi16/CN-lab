
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void goBackN() {

    int n, windowSize, lostPacket;

    cout << "\nEnter number of packets: ";
    cin >> n;

    cout << "Enter window size: ";
    cin >> windowSize;

    cout << "Enter packet number to simulate loss: ";
    cin >> lostPacket;

    cout << "\n===== GO-BACK-N PROTOCOL =====\n";

    int base = 1;
    bool lossOccurred = false;

    while (base <= n) {

        int end = min(base + windowSize - 1, n);

        cout << "\nSender Window: ";
        for (int i = base; i <= end; i++)
            cout << i << " ";

        cout << endl;

        int nextBase = base;

        for (int i = base; i <= end; i++) {

            cout << "Sending Packet " << i << endl;

            if (i == lostPacket && !lossOccurred) {

                cout << "Packet " << i << " lost!\n";

                for (int j = i + 1; j <= end; j++)
                    cout << "Packet " << j << " discarded by receiver.\n";

                cout << "ACK not received.\n";
                cout << "Go-Back-N triggered!\n";

                lossOccurred = true;
                break;
            }

            cout << "Packet " << i << " received.\n";
            cout << "ACK " << i << " received.\n";

            nextBase = i + 1;
        }

        if (nextBase == base) {
            cout << "\nRetransmitting from Packet " << base << endl;
            lostPacket = -1;
        }

        base = nextBase;
    }

    cout << "\nAll packets transmitted successfully!\n";
}

void selectiveRepeat() {

    int n, windowSize, lostPacket;

    cout << "\nEnter number of packets: ";
    cin >> n;

    cout << "Enter window size: ";
    cin >> windowSize;

    cout << "Enter packet number to simulate loss: ";
    cin >> lostPacket;

    cout << "\n===== SELECTIVE REPEAT PROTOCOL =====\n";

    vector<bool> received(n + 1, false);

    int base = 1;

    while (base <= n) {

        int end = min(base + windowSize - 1, n);

        cout << "\nSender Window: ";

        for (int i = base; i <= end; i++)
            cout << i << " ";

        cout << endl;

        for (int i = base; i <= end; i++) {

            if (received[i])
                continue;

            cout << "Sending Packet " << i << endl;

            if (i == lostPacket) {

                cout << "Packet " << i << " lost!\n";
                cout << "ACK " << i << " not received.\n";

                lostPacket = -1;
            }
            else {

                cout << "Packet " << i << " received.\n";
                cout << "ACK " << i << " received.\n";

                received[i] = true;
            }
        }

        for (int i = base; i <= end; i++) {

            if (!received[i]) {

                cout << "\nRetransmitting Packet " << i << endl;

                cout << "Packet " << i << " received successfully.\n";
                cout << "ACK " << i << " received.\n";

                received[i] = true;
            }
        }

        while (base <= n && received[base])
            base++;
    }

    cout << "\nAll packets transmitted successfully!\n";
}

int main() {

    int choice;

    do {

        cout << "\n===== SLIDING WINDOW PROTOCOL =====\n";
        cout << "1. Go-Back-N\n";
        cout << "2. Selective Repeat\n";
        cout << "3. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                goBackN();
                break;

            case 2:
                selectiveRepeat();
                break;

            case 3:
                cout << "Exiting program...\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 3);

    return 0;
}

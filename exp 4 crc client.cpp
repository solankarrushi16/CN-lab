
#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

string calculateCRC(string data, string gen) {
    int n = gen.length();
    string temp = data + string(n - 1, '0');

    for (int i = 0; i <= (int)temp.length() - n; i++) {
        if (temp[i] == '1') {
            for (int j = 0; j < n; j++) {
                temp[i + j] = (temp[i + j] == gen[j]) ? '0' : '1';
            }
        }
    }

    return temp.substr(temp.length() - n + 1);
}

bool isBinary(string s) {
    for (char c : s)
        if (c != '0' && c != '1') return false;
    return !s.empty();
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    string ip, data, gen, receivedData;

    cout << "Enter Server IP: ";
    cin >> ip;

    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5000);
    serverAddr.sin_addr.s_addr = inet_addr(ip.c_str());

    cout << "\nConnecting..." << endl;

    if (serverAddr.sin_addr.s_addr == INADDR_NONE ||
        connect(clientSocket, (sockaddr*)&serverAddr,
                sizeof(serverAddr)) == SOCKET_ERROR) {
        cout << "Connection failed! Check IP and server." << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    cout << "Connected successfully!" << endl;

    cout << "\nEnter data bits: ";
    cin >> data;

    cout << "Enter generator bits: ";
    cin >> gen;

    if (!isBinary(data) || !isBinary(gen) ||
        gen.length() < 2 || gen[0] != '1' ||
        gen.back() != '1' || data.empty()) {
        cout << "Invalid binary data or generator!" << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    string remainder = calculateCRC(data, gen);
    string transmittedData = data + remainder;

    cout << "\nCRC Remainder: " << remainder << endl;
    cout << "Transmitted Data: " << transmittedData << endl;

    cout << "\nEnter received data: ";
    cin >> receivedData;

    if (!isBinary(receivedData) ||
        receivedData.length() < gen.length()) {
        cout << "Invalid received data!" << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    string message = receivedData + "\n" + gen + "\n";

    int sent = send(clientSocket, message.c_str(),
                    message.length(), 0);

    if (sent == SOCKET_ERROR)
        cout << "Data transfer failed!" << endl;
    else
        cout << "\nData sent to server successfully!" << endl;

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}

//g++ client.cpp -o client.exe -lws2_32
//.\crc_client.exe
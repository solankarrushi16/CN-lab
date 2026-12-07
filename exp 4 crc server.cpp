
#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

string crcCheck(string data, string gen) {
    int n = gen.length();

    for (int i = 0; i <= (int)data.length() - n; i++) {
        if (data[i] == '1') {
            for (int j = 0; j < n; j++) {
                data[i + j] = (data[i + j] == gen[j]) ? '0' : '1';
            }
        }
    }

    return data.substr(data.length() - n + 1);
}

bool isBinary(string s) {
    for (char c : s)
        if (c != '0' && c != '1') return false;
    return !s.empty();
}

string receiveLine(SOCKET sock) {
    string s;
    char c;

    while (recv(sock, &c, 1, 0) > 0) {
        if (c == '\n') break;
        if (c != '\r') s += c;
    }

    return s;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5000);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(serverSocket, 5);

    cout << "Server started..." << endl;
    cout << "Waiting for client..." << endl;

    SOCKET clientSocket = accept(serverSocket, NULL, NULL);

    if (clientSocket == INVALID_SOCKET) {
        cout << "Connection failed!" << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "\nClient connected!" << endl;

    string receivedData = receiveLine(clientSocket);
    string generator = receiveLine(clientSocket);

    cout << "\nReceived Data: " << receivedData << endl;
    cout << "Generator: " << generator << endl;

    if (!isBinary(receivedData) || !isBinary(generator) ||
        generator.length() < 2 ||
        generator[0] != '1' ||
        generator.back() != '1' ||
        receivedData.length() < generator.length()) {
        cout << "Invalid data received!" << endl;
    }
    else {
        string remainder = crcCheck(receivedData, generator);

        cout << "Receiver Remainder: " << remainder << endl;

        if (remainder.find('1') == string::npos)
            cout << "No error detected." << endl;
        else
            cout << "Error detected!" << endl;
    }

    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}

//g++ server.cpp -o server.exe -lws2_32
//.\crc_server.exe
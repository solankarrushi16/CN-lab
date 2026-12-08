
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cmath>
#include <cctype>

#ifdef _WIN32
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
typedef int socklen_t;
#else
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
typedef int SOCKET;
#define closesocket close
#endif

using namespace std;

string receiveData(SOCKET client) {
    string message;
    char buffer[1024];
    int bytes;

    while ((bytes = recv(client, buffer, sizeof(buffer), 0)) > 0) {
        message.append(buffer, bytes);
    }

    return message;
}

bool sendData(SOCKET client, const string& response) {
    int totalSent = 0;

    while (totalSent < (int)response.size()) {
        int bytesSent = send(
            client,
            response.c_str() + totalSent,
            (int)response.size() - totalSent,
            0
        );

        if (bytesSent <= 0)
            return false;

        totalSent += bytesSent;
    }

    return true;
}

int main() {

#ifdef _WIN32
    WSADATA wsa;

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        cout << "Winsock initialization failed!" << endl;
        return 1;
    }
#endif

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocket < 0) {
        cout << "Socket creation failed!" << endl;
#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }

    int option = 1;

    setsockopt(
        serverSocket,
        SOL_SOCKET,
        SO_REUSEADDR,
        (const char*)&option,
        sizeof(option)
    );

    sockaddr_in serverAddress{};

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_addr.s_addr = INADDR_ANY;
    serverAddress.sin_port = htons(8080);

    if (bind(serverSocket, (sockaddr*)&serverAddress,
             sizeof(serverAddress)) < 0) {

        cout << "Port binding failed!" << endl;
        closesocket(serverSocket);

#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }

    if (listen(serverSocket, 5) < 0) {
        cout << "Listen failed!" << endl;
        closesocket(serverSocket);

#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }

    cout << "\n====================================\n";
    cout << "       TCP SERVER INITIALIZED       \n";
    cout << "====================================\n";
    cout << "Listening Port : 8080\n";
    cout << "Status         : Waiting for clients\n";
    cout << "====================================\n";

    while (true) {

        sockaddr_in clientAddress{};
        socklen_t addressLength = sizeof(clientAddress);

        SOCKET clientSocket = accept(
            serverSocket,
            (sockaddr*)&clientAddress,
            &addressLength
        );

        if (clientSocket < 0)
            continue;

        string clientIP = inet_ntoa(clientAddress.sin_addr);
        int clientPort = ntohs(clientAddress.sin_port);


        string request = receiveData(clientSocket);

        cout << "\nReceived Request: " << request << endl;

        stringstream input(request);

        string command;
        input >> command;

        string response;

        if (command == "CONNECT") {

            cout << "\nRequest Type : INITIAL CONNECTION\n";

            response = "SUCCESS: Client connected successfully!";
        }

        else if (command == "HELLO") {

            string message = request.substr(6);

            cout << "\nRequest Type : MESSAGE\n";
            cout << "Client Data  : " << message << endl;

            response = "Message delivered successfully. Hello Client!";
        }

        else if (command == "FILE") {

            string fileName;
            input >> fileName;

            size_t position = request.find('\n');

            string content;

            if (position != string::npos)
                content = request.substr(position + 1);

            cout << "\nRequest Type : FILE TRANSFER\n";
            cout << "File Name    : " << fileName << endl;
            cout << "Data Size    : " << content.size() << " bytes\n";

            ofstream output(
                ("received_" + fileName).c_str(),
                ios::binary
            );

            if (output) {

                output.write(content.data(), content.size());
                output.close();

                cout << "Transfer     : Completed\n";

                response = "File successfully received: " + fileName;
            }
            else {
                response = "ERROR: Unable to save file";
            }
        }

        else if (command == "CALC") {

            double num1, num2;
            char operation;

            if (!(input >> num1 >> operation >> num2)) {

                response = "ERROR: Invalid calculator request";
            }
            else {

                double answer = 0;
                bool valid = true;

                if (operation == '+')
                    answer = num1 + num2;

                else if (operation == '-')
                    answer = num1 - num2;

                else if (operation == '*')
                    answer = num1 * num2;

                else if (operation == '/' && num2 != 0)
                    answer = num1 / num2;

                else
                    valid = false;

                cout << "\nRequest Type : ARITHMETIC\n";
                cout << "Expression   : " << num1 << " "
                     << operation << " " << num2 << endl;

                if (valid) {

                    stringstream result;
                    result << "Calculated Answer = " << answer;

                    response = result.str();
                }
                else {

                    response = "ERROR: Invalid operator or division by zero";
                }
            }
        }

        else if (command == "TRIG") {

            string function;
            double angle;

            if (!(input >> function >> angle)) {

                response = "ERROR: Invalid trigonometric request";
            }
            else {

                for (char &ch : function)
                    ch = toupper(static_cast<unsigned char>(ch));

                double radians = angle * 3.14159265358979 / 180.0;

                stringstream result;

                cout << "\nRequest Type : TRIGONOMETRY\n";
                cout << "Function     : " << function << endl;
                cout << "Angle        : " << angle << " degrees\n";

                if (function == "SIN")
                    result << "Answer = " << sin(radians);

                else if (function == "COS")
                    result << "Answer = " << cos(radians);

                else if (function == "TAN" &&
                         fmod(angle, 180.0) == 90.0)
                    result << "ERROR: Tangent is undefined";

                else if (function == "TAN")
                    result << "Answer = " << tan(radians);

                else
                    result << "ERROR: Unsupported function";

                response = result.str();
            }
        }

        else {

            response = "ERROR: Unrecognized request";

            cout << "\nUnknown command received: "
                 << command << endl;
        }

        bool sent = sendData(clientSocket, response);

        cout << "\nServer Reply : " << response << endl;

        if (!sent)
            cout << "Warning: Response sending failed!" << endl;



#ifdef _WIN32
    WSACleanup();
#endif

    return 0;
}
}


#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
#define SHUT_WR SD_SEND
#else
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
typedef int SOCKET;
#define closesocket close
#endif

using namespace std;

string communicate(string data, string serverIP) {
    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (clientSocket < 0)
        return "ERROR: Socket creation failed";

    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = inet_addr(serverIP.c_str());

    if (serverAddress.sin_addr.s_addr == INADDR_NONE) {
        closesocket(clientSocket);
        return "ERROR: Invalid server IP";
    }

    if (connect(clientSocket, (sockaddr*)&serverAddress,
                sizeof(serverAddress)) < 0) {
        closesocket(clientSocket);
        return "ERROR: Server connection failed";
    }

    int totalSent = 0;

    while (totalSent < (int)data.size()) {
        int bytesSent = send(clientSocket,
                             data.c_str() + totalSent,
                             (int)data.size() - totalSent, 0);

        if (bytesSent <= 0) {
            closesocket(clientSocket);
            return "ERROR: Data sending failed";
        }

        totalSent += bytesSent;
    }

    shutdown(clientSocket, SHUT_WR);

    string response;
    char buffer[1024];
    int bytes;

    while ((bytes = recv(clientSocket, buffer, sizeof(buffer), 0)) > 0)
        response.append(buffer, bytes);

    closesocket(clientSocket);

    return response;
}

int main() {
#ifdef _WIN32
    WSADATA wsa;

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        cout << "Winsock initialization failed!" << endl;
        return 1;
    }
#endif

    string serverIP;

    cout << "\n====================================\n";
    cout << "          TCP CLIENT SYSTEM         \n";
    cout << "====================================\n";

    cout << "\nEnter Server IP Address: ";
    cin >> serverIP;

    cout << "\nConnecting to server...\n";

    string connectionResponse = communicate("CONNECT", serverIP);

    if (connectionResponse.find("SUCCESS") == string::npos) {
        cout << "\nConnection Failed!\n";
        cout << connectionResponse << endl;
#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }

    cout << "\n====================================\n";
    cout << "       CONNECTION SUCCESSFUL!       \n";
    cout << "====================================\n";
    cout << "Server Address : " << serverIP << endl;
    cout << "Server Port    : 8080\n";
    cout << "Status         : Connected\n";
    cout << "====================================\n";

    int option;

    do {
        cout << "\n========== MAIN MENU ==============\n";
        cout << " [1] Send a Text Message\n";
        cout << " [2] Transfer a File\n";
        cout << " [3] Arithmetic Operations\n";
        cout << " [4] Trigonometric Operations\n";
        cout << " [5] Disconnect\n";
        cout << "===================================\n";
        cout << "Select Service: ";

        cin >> option;

        if (option == 1) {
            string message;

            cout << "\nEnter your message: ";
            cin.ignore();
            getline(cin, message);

            string request = "HELLO " + message;

            cout << "\nConnecting to server...\n";
            cout << "Response: " << communicate(request, serverIP) << endl;
        }

        else if (option == 2) {
            string fileName;

            cout << "\nEnter the file path: ";
            cin >> fileName;

            ifstream file(fileName.c_str(), ios::binary);

            if (!file) {
                cout << "Unable to open the specified file.\n";
            }
            else {
                stringstream fileData;
                fileData << file.rdbuf();
                file.close();

                size_t slash = fileName.find_last_of("/\\");
                string shortName = (slash == string::npos)
                                   ? fileName
                                   : fileName.substr(slash + 1);

                string request = "FILE " + shortName + "\n" + fileData.str();

                cout << "\nUploading file to server...\n";
                cout << "Response: " << communicate(request, serverIP) << endl;
            }
        }

        else if (option == 3) {
            double first, second;
            char operation;

            cout << "\nFirst Number  : ";
            cin >> first;

            cout << "Operator (+ - * /): ";
            cin >> operation;

            cout << "Second Number : ";
            cin >> second;

            stringstream request;
            request << "CALC " << first << " " << operation << " " << second;

            cout << "\nProcessing calculation...\n";
            cout << communicate(request.str(), serverIP) << endl;
        }

        else if (option == 4) {
            string function;
            double angle;

            cout << "\nAvailable Functions: SIN, COS, TAN\n";
            cout << "Enter Function : ";
            cin >> function;

            cout << "Enter Angle (degrees): ";
            cin >> angle;

            stringstream request;
            request << "TRIG " << function << " " << angle;

            cout << "\nEvaluating expression...\n";
            cout << communicate(request.str(), serverIP) << endl;
        }

        else if (option == 5) {
            cout << "\nClient disconnected. Thank you!\n";
        }

        else {
            cout << "\nInvalid selection. Try again.\n";
        }

    } while (option != 5);

#ifdef _WIN32
    WSACleanup();
#endif

    return 0;
}

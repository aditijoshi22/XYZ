
#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

int main()
{
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);

    int choice;

    cout << "1. TCP Communication\n";
    cout << "2. UDP Communication\n";
    cout << "Enter choice: ";
    cin >> choice;

    SOCKET s;

    if (choice == 1)
        s = socket(AF_INET, SOCK_STREAM, 0);
    else
        s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    string message;
    char buffer[1024];
    int n;

    cout << "Enter message: ";
    getline(cin >> ws, message);

    // TCP Communication
    if (choice == 1)
    {

        connect(s, (sockaddr *)&addr, sizeof(addr));

        send(s, message.c_str(), message.size(), 0);

        n = recv(s, buffer, 1023, 0);
    }

    // UDP Communication
    else
    {

        sendto(s, message.c_str(), message.size(), 0,
               (sockaddr *)&addr, sizeof(addr));

        n = recvfrom(s, buffer, 1023, 0, NULL, NULL);
    }

    if (n > 0)
    {
        buffer[n] = '\0';
        cout << "Server: " << buffer << endl;
    }

    closesocket(s);
    WSACleanup();

    return 0;
}

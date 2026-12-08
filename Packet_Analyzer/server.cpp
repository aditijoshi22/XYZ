
#include <iostream>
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

    sockaddr_in addr = {}, client = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr *)&addr, sizeof(addr));

    char buffer[1024];
    int n, len = sizeof(client);

    cout << "Waiting for client...\n";

    // TCP Communication
    if (choice == 1)
    {

        listen(s, 1);

        SOCKET c = accept(s, NULL, NULL);

        n = recv(c, buffer, 1023, 0);

        if (n > 0)
        {
            buffer[n] = '\0';
            cout << "Received: " << buffer << endl;
        }

        send(c, "TCP ACK", 7, 0);

        closesocket(c);
    }

    // UDP Communication
    else
    {

        n = recvfrom(s, buffer, 1023, 0,
                     (sockaddr *)&client, &len);

        if (n > 0)
        {
            buffer[n] = '\0';
            cout << "Received: " << buffer << endl;
        }

        sendto(s, "UDP ACK", 7, 0,
               (sockaddr *)&client, len);
    }

    closesocket(s);
    WSACleanup();

    return 0;
}

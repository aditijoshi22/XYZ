
#include <iostream>
#include <fstream>
#include <winsock2.h>
using namespace std;

int main()
{
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr *)&addr, sizeof(addr));
    listen(s, 1);

    cout << "Waiting for client...\n";

    SOCKET client = accept(s, NULL, NULL);

    cout << "Client connected!\n";

    char choice, buffer[1024];
    int n;

    recv(client, &choice, 1, 0);

    ofstream file;

    if (choice == '1')
    {
        file.open("received.mp3", ios::binary);
        cout << "Receiving audio file...\n";
    }
    else if (choice == '2')
    {
        file.open("received.mp4", ios::binary);
        cout << "Receiving video file...\n";
    }

    // Receive file data
    while ((n = recv(client, buffer, 1024, 0)) > 0)
    {
        file.write(buffer, n);
    }

    file.close();

    if (n == 0 && file)
        cout << "File received successfully!";
    else
        cout << "Transfer failed!";

    closesocket(client);
    closesocket(s);
    WSACleanup();

    return 0;
}

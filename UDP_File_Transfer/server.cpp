
#include <iostream>
#include <fstream>
#include <winsock2.h>
using namespace std;

int main()
{
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in addr = {}, client = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr *)&addr, sizeof(addr));

    char choice, buffer[1024];
    int n, len = sizeof(client);

    cout << "Waiting for client...\n";

    recvfrom(s, &choice, 1, 0,
             (sockaddr *)&client, &len);

    ofstream file;

    if (choice == '1')
        file.open("received.py", ios::binary);

    else if (choice == '2')
        file.open("received.txt", ios::binary);

    else if (choice == '3')
        file.open("received.mp3", ios::binary);

    else if (choice == '4')
        file.open("received.mp4", ios::binary);

    cout << "Receiving file...\n";

    // Receive file contents
    while (true)
    {

        n = recvfrom(s, buffer, 1024, 0,
                     (sockaddr *)&client, &len);

        if (n <= 0)
            break;

        file.write(buffer, n);
    }

    file.close();

    if (n == 0 && file)
        cout << "File received successfully!";
    else
        cout << "Transfer failed!";

    closesocket(s);
    WSACleanup();

    return 0;
}

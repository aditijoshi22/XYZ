
#include <iostream>
#include <fstream>
#include <string>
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
    string message;
    int n;

    recv(client, &choice, 1, 0);

    // Say Hello
    if (choice == '1')
    {

        n = recv(client, buffer, 1023, 0);

        if (n > 0)
        {
            buffer[n] = '\0';
            cout << "Client: " << buffer << endl;
        }

        cout << "Enter reply: ";
        getline(cin, message);

        send(client, message.c_str(), message.size(), 0);
    }

    // File Transfer
    else if (choice == '2')
    {

        ofstream file("received.txt", ios::binary);

        while ((n = recv(client, buffer, 1024, 0)) > 0)
        {
            file.write(buffer, n);
        }

        file.close();

        if (n == 0)
            cout << "File received successfully!";
        else
            cout << "File transfer failed!";
    }

    closesocket(client);
    closesocket(s);
    WSACleanup();

    return 0;
}

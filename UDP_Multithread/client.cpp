
#include <iostream>
#include <string>
#include <winsock2.h>
#include <windows.h>
using namespace std;

// Receiving thread
DWORD WINAPI receiveMsg(LPVOID arg)
{
    SOCKET s = (SOCKET)arg;

    char buffer[1024];
    int n;

    while (true)
    {
        n = recvfrom(s, buffer, 1023, 0, NULL, NULL);

        if (n <= 0)
            break;

        buffer[n] = '\0';

        if (string(buffer) == "exit")
            break;

        cout << "\nServer: " << buffer << endl;
    }

    cout << "Chat ended!\n";
    return 0;
}

int main()
{
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server = {}, client = {};

    client.sin_family = AF_INET;
    client.sin_port = htons(5001);
    client.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr *)&client, sizeof(client));

    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    cout << "UDP Client Started!\n";
    cout << "Type exit to stop chatting.\n";

    HANDLE t = CreateThread(NULL, 0, receiveMsg,
                            (LPVOID)s, 0, NULL);

    string message;

    while (getline(cin, message))
    {

        sendto(s, message.c_str(), message.size(), 0,
               (sockaddr *)&server, sizeof(server));

        if (message == "exit")
            break;
    }

    closesocket(s);

    WaitForSingleObject(t, INFINITE);
    CloseHandle(t);

    WSACleanup();

    return 0;
}

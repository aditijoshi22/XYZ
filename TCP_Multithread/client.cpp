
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

    while ((n = recv(s, buffer, 1023, 0)) > 0)
    {
        buffer[n] = '\0';
        cout << "\nServer: " << buffer << endl;
    }

    cout << "\nServer disconnected!\n";

    return 0;
}

int main()
{
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr *)&addr, sizeof(addr));

    cout << "Connected to server!\n";
    cout << "Type exit to stop chatting.\n";

    // Create receiving thread
    HANDLE t = CreateThread(NULL, 0, receiveMsg,
                            (LPVOID)s, 0, NULL);

    string message;

    // Main thread sends messages
    while (getline(cin, message))
    {

        if (message == "exit")
            break;
        cout << "You: " << message << endl;
        message += "\n";

        if (send(s, message.c_str(),
                 message.size(), 0) <= 0)
            break;
    }

    shutdown(s, SD_BOTH);

    WaitForSingleObject(t, INFINITE);
    CloseHandle(t);

    closesocket(s);
    WSACleanup();

    return 0;
}

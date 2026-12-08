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
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    char choice, buffer[1024];
    string message, filename;
    int n;

    cout << "1. Say Hello\n";
    cout << "2. File Transfer\n";
    cout << "Enter choice: ";
    cin >> choice;
    cin.ignore();

    ifstream file;

    if (choice == '2')
    {
        cout << "Enter filename: ";
        getline(cin, filename);

        file.open(filename, ios::binary);

        if (!file)
        {
            cout << "File not found!";
            closesocket(s);
            WSACleanup();
            return 1;
        }
    }

    connect(s, (sockaddr *)&addr, sizeof(addr));

    send(s, &choice, 1, 0);

    // Say Hello
    if (choice == '1')
    {

        cout << "Enter message: ";
        getline(cin, message);

        send(s, message.c_str(), message.size(), 0);

        n = recv(s, buffer, 1023, 0);

        if (n > 0)
        {
            buffer[n] = '\0';
            cout << "Server: " << buffer << endl;
        }
    }

    // File Transfer
    else if (choice == '2')
    {

        while (file.read(buffer, 1024) || file.gcount() > 0)
        {

            n = file.gcount();
            int sent = 0;

            while (sent < n)
            {
                int k = send(s, buffer + sent, n - sent, 0);

                if (k <= 0)
                {
                    cout << "Transfer failed!";
                    closesocket(s);
                    WSACleanup();
                    return 1;
                }

                sent += k;
            }
        }

        file.close();
        shutdown(s, SD_SEND);

        cout << "File sent successfully!";
    }

    closesocket(s);
    WSACleanup();

    return 0;
}

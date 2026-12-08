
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
    string filename;
    int n;

    cout << "1. Audio File Transfer\n";
    cout << "2. Video File Transfer\n";
    cout << "Enter choice: ";
    cin >> choice;

    if (choice != '1' && choice != '2')
    {
        cout << "Invalid choice!";
        return 1;
    }

    cout << "Enter filename: ";
    cin >> filename;

    ifstream file(filename, ios::binary);

    if (!file)
    {
        cout << "File not found!";
        return 1;
    }

    connect(s, (sockaddr *)&addr, sizeof(addr));

    send(s, &choice, 1, 0);

    // Read and send file data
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

    cout << "File data sent successfully!";

    closesocket(s);
    WSACleanup();

    return 0;
}

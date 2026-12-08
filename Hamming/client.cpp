#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

int main()
{
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    int c[13] = {}, j = 0;
    string data, received;

    cout << "Enter 7/8 data bits: ";
    cin >> data;

    int n = data.size() + 4;

    // Place data bits
    for (int i = 1; i <= n; i++)
    {
        if (i != 1 && i != 2 && i != 4 && i != 8)
            c[i] = data[j++] - '0';
    }

    // Calculate parity bits
    for (int p = 1; p <= 8; p *= 2)
    {
        for (int i = 1; i <= n; i++)
        {
            if (i & p)
                c[p] ^= c[i];
        }
    }

    cout << "Hamming Code: ";
    for (int i = 1; i <= n; i++)
        cout << c[i];

    cout << "\nEnter code to send: ";
    cin >> received;

    sendto(s, received.c_str(), received.size(), 0,
           (sockaddr *)&addr, sizeof(addr));

    cout << "Code sent!";

    closesocket(s);
    WSACleanup();

    return 0;
}

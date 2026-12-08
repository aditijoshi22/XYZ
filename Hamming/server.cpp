
#include <iostream>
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
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr *)&addr, sizeof(addr));

    char received[100];
    int c[13], error = 0;

    cout << "Waiting for client...\n";

    int n = recvfrom(s, received, 99, 0, NULL, NULL);

    if (n != 11 && n != 12)
    {
        cout << "Invalid code!";
        closesocket(s);
        WSACleanup();
        return 0;
    }

    received[n] = '\0';

    cout << "Received Code: " << received << endl;

    for (int i = 1; i <= n; i++)
        c[i] = received[i - 1] - '0';

    // Calculate syndrome
    for (int p = 1; p <= 8; p *= 2)
    {
        int parity = 0;

        for (int i = 1; i <= n; i++)
        {
            if (i & p)
                parity ^= c[i];
        }

        error += parity * p;
    }

    // Detect and correct error
    if (error == 0)
    {
        cout << "No error detected!";
    }
    else if (error <= n)
    {
        cout << "Error at position: " << error;

        c[error] ^= 1;

        cout << "\nCorrected Code: ";
        for (int i = 1; i <= n; i++)
            cout << c[i];
    }
    else
    {
        cout << "Invalid error position!";
    }

    closesocket(s);
    WSACleanup();

    return 0;
}

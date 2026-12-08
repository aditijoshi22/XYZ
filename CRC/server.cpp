
#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

string divide(string data, string key)
{
    int n = data.size();
    int m = key.size();

    for (int i = 0; i <= n - m; i++)
    {
        if (data[i] == '1')
        {
            for (int j = 0; j < m; j++)
                data[i + j] = (data[i + j] == key[j]) ? '0' : '1';
        }
    }

    return data.substr(n - m + 1);
}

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

    char buffer[100];
    string key, rem;
    int len = sizeof(client);

    cout << "Enter generator key: ";
    cin >> key;

    cout << "Waiting for client...\n";

    while (true)
    {
        int n = recvfrom(s, buffer, 99, 0,
                         (sockaddr *)&client, &len);

        buffer[n] = '\0';

        cout << "\nReceived Codeword: " << buffer;

        rem = divide(buffer, key);

        cout << "\nRemainder: " << rem;

        if (rem == string(key.size() - 1, '0'))
        {
            cout << "\nNo error detected!";
            cout << "\nSending ACK";

            sendto(s, "1", 1, 0,
                   (sockaddr *)&client, len);
            break;
        }
        else
        {
            cout << "\nError detected!";
            cout << "\nSending NACK\n";

            sendto(s, "0", 1, 0,
                   (sockaddr *)&client, len);
        }
    }

    closesocket(s);
    WSACleanup();

    return 0;
}

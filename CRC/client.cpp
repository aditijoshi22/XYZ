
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

    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    string data, key, crc, code, received;
    char ack[10];

    cout << "Enter data bits: ";
    cin >> data;

    cout << "Enter generator key: ";
    cin >> key;

    // Generate CRC
    crc = divide(data + string(key.size() - 1, '0'), key);
    code = data + crc;

    cout << "CRC: " << crc;
    cout << "\nCodeword: " << code;

    cout << "\nEnter codeword to send: ";
    cin >> received;

    sendto(s, received.c_str(), received.size(), 0,
           (sockaddr *)&addr, sizeof(addr));

    // Receive acknowledgement
    recvfrom(s, ack, 10, 0, NULL, NULL);

    if (ack[0] == '0')
    {
        cout << "NACK received!";
        cout << "\nRetransmitting: " << code;

        sendto(s, code.c_str(), code.size(), 0,
               (sockaddr *)&addr, sizeof(addr));

        recvfrom(s, ack, 10, 0, NULL, NULL);
    }

    if (ack[0] == '1')
        cout << "\nACK received successfully!";

    closesocket(s);
    WSACleanup();

    return 0;
}

#include <iostream>
#include <string>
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

    int choice, expected = 0, count = 0;
    int len = sizeof(client);
    bool lost = false;
    char buffer[1024];

    cout << "0. No packet loss\n";
    cout << "1. Drop first data frame\n";
    cout << "2. Drop first ACK\n";
    cout << "Enter choice: ";
    cin >> choice;

    cout << "\nWaiting for client...\n";

    while (count < 3)
    {
        int n = recvfrom(s, buffer, 1023, 0,
                         (sockaddr *)&client, &len);

        if (n <= 0)
            continue;

        buffer[n] = '\0';
        string frame = buffer;

        cout << "\nReceived Frame: " << frame << endl;

        int seq = frame[0] - '0';

        // Simulate data loss
        if (choice == 1 && !lost)
        {
            cout << "Data frame lost!\n";
            lost = true;
            continue;
        }

        // Check for duplicate frame
        if (seq == expected)
        {
            cout << "Message: " << frame.substr(2) << endl;
            expected = 1 - expected;
            count++;
        }
        else
        {
            cout << "Duplicate frame discarded!\n";
        }

        // Simulate ACK loss
        if (choice == 2 && !lost)
        {
            cout << "ACK lost!\n";
            lost = true;
            continue;
        }

        string ack = "ACK|" + to_string(seq);

        sendto(s, ack.c_str(), ack.size(), 0,
               (sockaddr *)&client, len);

        cout << "ACK " << seq << " sent!\n";
    }

    cout << "\nAll frames received successfully!";

    closesocket(s);
    WSACleanup();

    return 0;
}

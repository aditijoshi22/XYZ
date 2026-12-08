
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

    int timeout = 2000;
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO,
               (char *)&timeout, sizeof(timeout));

    int total, window;
    int base = 0, next = 0;
    char buffer[100];

    cout << "Enter total frames: ";
    cin >> total;

    cout << "Enter window size: ";
    cin >> window;

    while (base < total)
    {

        // Send frames within window
        while (next < base + window && next < total)
        {

            string frame = "DATA|" + to_string(next);

            sendto(s, frame.c_str(), frame.size(), 0,
                   (sockaddr *)&addr, sizeof(addr));

            cout << "Sent Frame: " << next << endl;

            next++;
        }

        // Receive cumulative ACK
        int n = recvfrom(s, buffer, 99, 0, NULL, NULL);

        if (n > 0)
        {
            buffer[n] = '\0';

            int ack = stoi(string(buffer).substr(4));

            cout << "Received ACK: " << ack << endl;

            if (ack >= base && ack < next)
                base = ack + 1;
        }
        else
        {
            // Go back to unacknowledged frame
            cout << "\nTimeout! Retransmitting from Frame "
                 << base << endl;

            next = base;
        }
    }

    cout << "\nAll frames sent successfully!";

    closesocket(s);
    WSACleanup();

    return 0;
}

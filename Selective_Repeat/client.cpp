
#include <iostream>
#include <string>
#include <vector>
#include <winsock2.h>
#include <windows.h>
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

    int timeout = 100;
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO,
               (char *)&timeout, sizeof(timeout));

    int total, window, base = 0, next = 0;
    char buffer[100];

    cout << "Enter total frames: ";
    cin >> total;

    cout << "Enter window size: ";
    cin >> window;

    vector<bool> acked(total, false);
    vector<DWORD> timer(total, 0);

    while (base < total)
    {

        // Send frames within window
        while (next < base + window && next < total)
        {

            string frame = "DATA|" + to_string(next);

            sendto(s, frame.c_str(), frame.size(), 0,
                   (sockaddr *)&addr, sizeof(addr));

            cout << "Sent Frame: " << next << endl;

            timer[next] = GetTickCount();
            next++;
        }

        // Receive individual ACK
        int n = recvfrom(s, buffer, 99, 0, NULL, NULL);

        if (n > 0)
        {
            buffer[n] = '\0';

            int ack = stoi(string(buffer).substr(4));

            if (ack >= base && ack < next)
            {
                acked[ack] = true;
                cout << "Received ACK: " << ack << endl;
            }
        }

        // Slide sender window
        while (base < next && acked[base])
            base++;

        // Retransmit only timed-out frames
        for (int i = base; i < next; i++)
        {

            if (!acked[i] &&
                GetTickCount() - timer[i] >= 2000)
            {

                string frame = "DATA|" + to_string(i);

                sendto(s, frame.c_str(), frame.size(), 0,
                       (sockaddr *)&addr, sizeof(addr));

                cout << "\nTimeout! Resent Frame: "
                     << i << endl;

                timer[i] = GetTickCount();
            }
        }
    }

    cout << "\nAll frames sent successfully!";

    closesocket(s);
    WSACleanup();

    return 0;
}

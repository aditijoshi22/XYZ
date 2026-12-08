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

    // Set timeout to 2 seconds
    int timeout = 2000;
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO,
               (char *)&timeout, sizeof(timeout));

    int seq = 0;
    string message, frame;
    char buffer[100];

    for (int i = 1; i <= 3; i++)
    {

        cout << "\nEnter message " << i << ": ";
        getline(cin >> ws, message);

        frame = to_string(seq) + "|" + message;

        while (true)
        {
            cout << "Sending Frame: " << frame << endl;

            sendto(s, frame.c_str(), frame.size(), 0,
                   (sockaddr *)&addr, sizeof(addr));

            int n = recvfrom(s, buffer, 99, 0,
                             NULL, NULL);

            if (n > 0)
            {
                buffer[n] = '\0';

                if (string(buffer) == "ACK|" + to_string(seq))
                {
                    cout << "ACK " << seq << " received!\n";
                    seq = 1 - seq;
                    break;
                }
            }

            cout << "Timeout or wrong ACK!\n";
            cout << "Retransmitting frame...\n";
        }
    }

    cout << "\nAll frames sent successfully!";

    closesocket(s);
    WSACleanup();

    return 0;
}

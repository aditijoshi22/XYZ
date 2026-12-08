
#include <iostream>
#include <string>
#include <vector>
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

    int total, window, drop, base = 0;
    int len = sizeof(client);
    bool lost = false;
    char buffer[100];

    cout << "Enter total frames: ";
    cin >> total;

    cout << "Enter window size: ";
    cin >> window;

    cout << "Enter frame to drop (-1 for no loss): ";
    cin >> drop;

    vector<bool> received(total, false);

    cout << "\nWaiting for client...\n";

    while (base < total)
    {

        int n = recvfrom(s, buffer, 99, 0,
                         (sockaddr *)&client, &len);

        if (n <= 0)
            continue;

        buffer[n] = '\0';

        int seq = stoi(string(buffer).substr(5));

        cout << "\nReceived Frame: " << seq;

        // Simulate frame loss once
        if (seq == drop && !lost)
        {
            cout << " -> Lost\n";
            lost = true;
            continue;
        }

        if (seq < 0 || seq >= total)
            continue;

        // Accept frames inside receiver window
        if (seq >= base && seq < base + window)
        {

            received[seq] = true;

            if (seq == base)
                cout << " -> Accepted\n";
            else
                cout << " -> Buffered\n";
        }
        else if (seq < base && received[seq])
        {
            cout << " -> Duplicate\n";
        }
        else
        {
            cout << " -> Outside window\n";
            continue;
        }

        // Send individual ACK
        string ack = "ACK|" + to_string(seq);

        sendto(s, ack.c_str(), ack.size(), 0,
               (sockaddr *)&client, len);

        cout << "Sent " << ack << endl;

        // Deliver frames in order
        while (base < total && received[base])
        {
            cout << "Delivered Frame: " << base << endl;
            base++;
        }
    }

    cout << "\nAll frames received successfully!";

    closesocket(s);
    WSACleanup();

    return 0;
}

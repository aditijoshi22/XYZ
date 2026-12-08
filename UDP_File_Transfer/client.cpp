
#include <iostream>
#include <fstream>
#include <string>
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

    char choice, buffer[1024];
    string filename;
    int n;

    cout << "1. Script File\n";
    cout << "2. Text File\n";
    cout << "3. Audio File\n";
    cout << "4. Video File\n";

    cout << "Enter choice: ";
    cin >> choice;

    cout << "Enter filename: ";
    cin >> filename;

    ifstream file(filename, ios::binary);

    if (!file)
    {
        cout << "File not found!";
        return 1;
    }

    // Send file type
    sendto(s, &choice, 1, 0,
           (sockaddr *)&addr, sizeof(addr));

    // Read and send file contents
    while (file.read(buffer, 1024) || file.gcount() > 0)
    {

        n = file.gcount();

        sendto(s, buffer, n, 0,
               (sockaddr *)&addr, sizeof(addr));

        Sleep(1);
    }

    // Send empty packet to indicate end of file
    sendto(s, "", 0, 0,
           (sockaddr *)&addr, sizeof(addr));

    file.close();

    cout << "File data sent successfully!";

    closesocket(s);
    WSACleanup();

    return 0;
}

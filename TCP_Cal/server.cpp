
#include <iostream>
#include <cmath>
#include <winsock2.h>
using namespace std;

int main()
{
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr *)&addr, sizeof(addr));
    listen(s, 1);

    cout << "Waiting for client...\n";

    SOCKET client = accept(s, NULL, NULL);

    cout << "Client connected!\n";

    double data[3], result = 0;

    recv(client, (char *)data, sizeof(data), 0);

    int choice = data[0];
    double a = data[1];
    double b = data[2];

    // Convert degrees into radians
    double rad = a * 3.141592653589793 / 180;

    switch (choice)
    {
    case 1:
        result = a + b;
        break;

    case 2:
        result = a - b;
        break;

    case 3:
        result = a * b;
        break;

    case 4:
        result = (b != 0) ? a / b : NAN;
        break;

    case 5:
        result = sin(rad);
        break;

    case 6:
        result = cos(rad);
        break;

    case 7:
        result = (abs(cos(rad)) < 0.00000001)
                     ? NAN
                     : tan(rad);
        break;

    default:
        result = NAN;
    }

    cout << "Received choice: " << choice << endl;
    cout << "Result: " << result << endl;

    send(client, (char *)&result, sizeof(result), 0);

    cout << "Result sent to client!";

    closesocket(client);
    closesocket(s);
    WSACleanup();

    return 0;
}

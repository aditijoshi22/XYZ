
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
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr *)&addr, sizeof(addr));

    int choice;
    double a, b = 0, result;

    cout << "--- Arithmetic Calculator ---\n";
    cout << "1. Addition\n";
    cout << "2. Subtraction\n";
    cout << "3. Multiplication\n";
    cout << "4. Division\n";

    cout << "\n--- Trigonometric Calculator ---\n";
    cout << "5. Sine\n";
    cout << "6. Cosine\n";
    cout << "7. Tangent\n";

    cout << "\nEnter choice: ";
    cin >> choice;

    if (choice >= 1 && choice <= 4)
    {
        cout << "Enter two numbers: ";
        cin >> a >> b;
    }
    else if (choice >= 5 && choice <= 7)
    {
        cout << "Enter angle in degrees: ";
        cin >> a;
    }
    else
    {
        cout << "Invalid choice!";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    double data[3] = {(double)choice, a, b};

    send(s, (char *)data, sizeof(data), 0);

    recv(s, (char *)&result, sizeof(result), 0);

    if (isnan(result))
        cout << "Result is undefined!";
    else
        cout << "Result: " << result << endl;

    closesocket(s);
    WSACleanup();

    return 0;
}


#include <iostream>
#include <string>
using namespace std;

int main()
{
    string data, received;
    int c[13] = {}, j = 0, error = 0;

    cout << "Enter 7/8 data bits: ";
    cin >> data;

    if (data.size() != 7 && data.size() != 8)
    {
        cout << "Invalid data length!";
        return 0;
    }

    int n = data.size() + 4;

    // Place data bits
    for (int i = 1; i <= n; i++)
    {
        if (i != 1 && i != 2 && i != 4 && i != 8)
            c[i] = data[j++] - '0';
    }

    // Calculate parity bits
    for (int p = 1; p <= 8; p *= 2)
    {
        for (int i = 1; i <= n; i++)
        {
            if (i & p)
                c[p] ^= c[i];
        }
    }

    cout << "Hamming Code: ";
    for (int i = 1; i <= n; i++)
        cout << c[i];

    cout << "\nEnter received code: ";
    cin >> received;

    if (received.size() != n)
    {
        cout << "Invalid code length!";
        return 0;
    }

    // Store received code
    for (int i = 1; i <= n; i++)
        c[i] = received[i - 1] - '0';

    // Calculate syndrome
    for (int p = 1; p <= 8; p *= 2)
    {
        int parity = 0;

        for (int i = 1; i <= n; i++)
        {
            if (i & p)
                parity ^= c[i];
        }

        error += parity * p;
    }

    // Detect and correct error
    if (error == 0)
    {
        cout << "No error detected!";
    }
    else if (error <= n)
    {
        cout << "Error at position: " << error;

        c[error] ^= 1;

        cout << "\nCorrected Code: ";

        for (int i = 1; i <= n; i++)
            cout << c[i];
    }
    else
    {
        cout << "Invalid error position!";
    }

    return 0;
}

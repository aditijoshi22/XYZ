
#include <iostream>
#include <string>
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
            {
                data[i + j] =
                    (data[i + j] == key[j]) ? '0' : '1';
            }
        }
    }

    return data.substr(n - m + 1);
}

int main()
{
    string data, key, crc, code, received, rem;

    cout << "Enter data bits: ";
    cin >> data;

    cout << "Enter generator bits: ";
    cin >> key;

    // Generate CRC
    crc = divide(data + string(key.size() - 1, '0'), key);

    code = data + crc;

    cout << "CRC: " << crc << endl;
    cout << "Codeword: " << code << endl;

    // Receiver side
    cout << "Enter received codeword: ";
    cin >> received;

    rem = divide(received, key);

    cout << "Remainder: " << rem << endl;

    // Error detection
    if (rem == string(key.size() - 1, '0'))
    {
        cout << "No error detected!";
    }
    else
    {
        cout << "Error detected!";
        cout << "\nNACK sent!";
        cout << "\nRetransmitting: " << code;

        rem = divide(code, key);

        cout << "\nNew Remainder: " << rem;
        cout << "\nACK received successfully!";
    }

    return 0;
}

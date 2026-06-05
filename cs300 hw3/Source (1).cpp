#include "HashTable.h"
#include <iostream>
#include <string>

using namespace std;

int main() {
    int n;
    cout << "Enter number of authorized QR files to load: ";
    cin >> n;

    HashTable ht(25);

    for (int i = 1; i <= n; i++) {
        string filename = "./QR/qr" + to_string(i) + ".txt";
        cout << "Processing " << filename << "\n";
        int encoded[QR_SIZE];
        readQRFile(filename, encoded);
        ht.insert(encoded);
    }

    int selector;
    while (true) {
        cout << "Select operation:\n";
        cout << "1 -> Find QR\n";
        cout << "2 -> Remove QR\n";
        cout << "3 -> Terminate\n";
        cout << "Enter selector: ";
        cin >> selector;

        if (selector == 3) {
            cout << "Terminating program.\n";
            break;
        }

        string filename;
        cout << "Enter QR filename: ";
        cin >> filename;

        int encoded[QR_SIZE];
        readQRFile(filename, encoded);
        cout << "Row Encoding: ";
        printEncoded(encoded);
        cout << "\n";

        if (selector == 1) {
            ht.find(encoded);
        }
        else if (selector == 2) {
            ht.remove(encoded); 
        }
    }

    return 0;
}
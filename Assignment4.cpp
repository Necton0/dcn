#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

// Function to calculate parity bits
void calculateParityBits(vector<int>& dataBits) {
    int r = 0; 
    int m = dataBits.size();
    
    // Find number of parity bits needed
    while (pow(2, r) < m + r + 1) {
        r++;
    }
    
    int n = m + r; // Total bits
    vector<int> hammingCode(n, 0);
    
    int j = 0;

    // Place data bits and parity bits
    for (int i = 0; i < n; i++) {
        if ((i + 1) & i) {
            hammingCode[i] = dataBits[j++];
        } else {
            hammingCode[i] = 0;
        }
    }

    // Calculate parity bits
    for (int i = 0; i < r; i++) {
        int parity = 0;
        for (int j = 0; j < n; j++) {
            if (((j + 1) & (1 << i)) != 0) {
                parity ^= hammingCode[j];
            }
        }
        hammingCode[(1 << i) - 1] = parity;
    }

    // Print Hamming Code
    cout << "Hamming Code: ";
    for (int i = 0; i < n; i++) {
        cout << hammingCode[i];
    }
    cout << endl;
}

// Function to detect and correct errors
void detectAndCorrectErrors(vector<int>& receivedCode) {
    int r = 0;
    int n = receivedCode.size();

    while (pow(2, r) < n) {
        r++;
    }

    int errorPosition = 0;

    for (int i = 0; i < r; i++) {
        int parity = 0;
        for (int j = 0; j < n; j++) {
            if (((j + 1) & (1 << i)) != 0) {
                parity ^= receivedCode[j];
            }
        }
        if (parity != 0) {
            errorPosition += (1 << i);
        }
    }

    if (errorPosition == 0) {
        cout << "No error detected!" << endl;
    } else {
        cout << "Error detected at position: " << errorPosition << endl;

        // Correct the error
        receivedCode[errorPosition - 1] ^= 1;

        cout << "Corrected Hamming Code: ";
        for (int i = 0; i < n; i++) {
            cout << receivedCode[i];
        }
        cout << endl;
    }
}

int main() {
    string input;
    cout << "Enter a 7-bit ASCII message: ";
    cin >> input;

    if (input.length() != 7) {
        cout << "Please enter exactly 7 bits of data." << endl;
        return 1;
    }

    vector<int> dataBits(input.length());

    for (int i = 0; i < input.length(); i++) {
        dataBits[i] = input[i] - '0';
    }

    // Generate Hamming Code
    calculateParityBits(dataBits);

    // Simulate received code (introduce error)
    vector<int> receivedCode = dataBits;
    receivedCode[3] = !receivedCode[3]; // flip one bit

    // Detect and correct error
    detectAndCorrectErrors(receivedCode);

    return 0;
}

#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

// Function to simulate ACK (70% success)
bool isAckReceived() {
    return (rand() % 10) < 7;
}

// -------------------- GO-BACK-N --------------------
void goBackN(int frames, int windowSize) {
    cout << "\n--- Go-Back-N Protocol ---\n";

    int base = 0;
    int nextSeqNum = 0;

    while (base < frames) {

        // Send frames within window
        while (nextSeqNum < base + windowSize && nextSeqNum < frames) {
            cout << "Sending Frame " << nextSeqNum << endl;
            nextSeqNum++;
        }

        // Simulate ACKs
        bool allAcked = true;

        for (int i = base; i < nextSeqNum; i++) {
            if (isAckReceived()) {
                cout << "ACK received for Frame " << i << endl;
                base = i + 1;  // slide window
            } else {
                cout << "Frame " << i << " lost! Timeout...\n";
                cout << "Resending from Frame " << i << endl;
                base = i;
                nextSeqNum = base; // go back
                allAcked = false;
                break;
            }
        }

        if (allAcked) {
            cout << "Window moved forward\n";
        }
    }

    cout << "All frames sent successfully.\n";
}

// -------------------- SELECTIVE REPEAT --------------------
void selectiveRepeat(int frames, int windowSize) {
    cout << "\n--- Selective Repeat Protocol ---\n";

    bool ack[100] = {false};
    int base = 0;

    while (base < frames) {

        // Send frames in window
        for (int i = base; i < base + windowSize && i < frames; i++) {
            if (!ack[i]) {
                cout << "Sending Frame " << i << endl;

                if (isAckReceived()) {
                    cout << "ACK received for Frame " << i << endl;
                    ack[i] = true;
                } else {
                    cout << "Frame " << i << " lost!\n";
                }
            }
        }

        // Slide window forward
        while (ack[base] && base < frames) {
            base++;
        }

        // Retransmit only lost frames
        cout << "Resending lost frames if any...\n";
    }

    cout << "All frames sent successfully.\n";
}

// -------------------- MAIN --------------------
int main() {
    srand(time(0));

    int frames = 10;
    int windowSize = 4;
    int choice;

    cout << "Choose Protocol:\n";
    cout << "1. Go-Back-N\n";
    cout << "2. Selective Repeat\n";
    cout << "Enter choice: ";
    cin >> choice;

    if (choice == 1) {
        goBackN(frames, windowSize);
    } else if (choice == 2) {
        selectiveRepeat(frames, windowSize);
    } else {
        cout << "Invalid choice!\n";
    }

    return 0;
}

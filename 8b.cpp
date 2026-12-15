#include <iostream>
using namespace std;

int main() {
    int bucketSize, tokenRate, n;
    int tokens = 0, packetSize;

    cout << "Enter bucket capacity: ";
    cin >> bucketSize;

    cout << "Enter token generation rate: ";
    cin >> tokenRate;

    cout << "Enter number of packets: ";
    cin >> n;

    for (int i = 1; i <= n; i++) {
        tokens += tokenRate;

        if (tokens > bucketSize) {
            tokens = bucketSize;
        }

        cout << "\nEnter packet size for packet " << i << ": ";
        cin >> packetSize;

        if (tokens >= packetSize) {
            tokens -= packetSize;
            cout << "Packet transmitted successfully.\n";
        } else {
            cout << "Not enough tokens! Packet discarded.\n";
        }

        cout << "Available tokens: " << tokens << endl;
    }

    return 0;
}

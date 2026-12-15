#include <iostream>
using namespace std;

int main() {
    int bucketSize, outputRate, n;
    int incoming, stored = 0;

    cout << "Enter bucket capacity: ";
    cin >> bucketSize;

    cout << "Enter output rate: ";
    cin >> outputRate;

    cout << "Enter number of incoming packets: ";
    cin >> n;

    for (int i = 1; i <= n; i++) {
        cout << "\nEnter packet size for packet " << i << ": ";
        cin >> incoming;

        if (incoming + stored > bucketSize) {
            cout << "Bucket overflow! Packet discarded.\n";
        } else {
            stored += incoming;
            cout << "Packet accepted.\n";
        }

        cout << "Packets in bucket: " << stored << endl;

        if (stored >= outputRate) {
            stored -= outputRate;
            cout << "Packets sent: " << outputRate << endl;
        } else {
            cout << "Packets sent: " << stored << endl;
            stored = 0;
        }

        cout << "Packets remaining: " << stored << endl;
    }

    return 0;
}

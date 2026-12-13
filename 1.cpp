#include <iostream>
#include <string>
#include <algorithm>
#include <ctime>
using namespace std;

struct Frame {
    int fnum;
    string content;
};
void sorting(int n, Frame F[]) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (F[j].fnum > F[j + 1].fnum) {
                // Swap
                swap(F[j], F[j + 1]);
            }
        }
    }
}

int main() {
    srand(time(0));      

    int n;
    cout << "Enter the number of frames: ";
    cin >> n;

    Frame F[n];

    cout << "Enter the frame details:\n";
    for (int i = 0; i < n; i++) {
        cout << "\nEnter frame number: ";
        cin >> F[i].fnum;
        cout << "Enter frame content: ";
        cin >> F[i].content;
    }

    random_shuffle(F, F + n);
    cout << "\nBefore Sorting (Shuffled frames):\n";
    for (int i = 0; i < n; i++)
        cout << F[i].content << " ";
    sorting(n, F);
    cout << "\n\nAfter Sorting the frames:\n";
    for (int i = 0; i < n; i++)
        cout << F[i].content << " ";

    cout << endl;
    return 0;
}

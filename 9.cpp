#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int main()
{
    int maxQueue, n, packet, queue = 0;
    float minThreshold, maxThreshold, avgQueue = 0;
    float maxProbability, probability;

    srand(time(0));

    cout << "Enter maximum queue size: ";
    cin >> maxQueue;

    cout << "Enter minimum threshold: ";
    cin >> minThreshold;

    cout << "Enter maximum threshold: ";
    cin >> maxThreshold;

    cout << "Enter maximum drop probability: ";
    cin >> maxProbability;

    cout << "Enter number of packets: ";
    cin >> n;

    if (maxQueue <= 0 || minThreshold < 0 ||
        maxThreshold <= minThreshold ||
        maxProbability < 0 || maxProbability > 1 || n < 0)
    {
        cout << "Invalid input";
        return 0;
    }

    for (int i = 1; i <= n; i++)
    {
        cout << "\nEnter packet size: ";
        cin >> packet;

        if (packet <= 0)
        {
            cout << "Invalid packet size";
            continue;
        }

        avgQueue = (avgQueue + queue) / 2;

        if (avgQueue < minThreshold)
            probability = 0;
        else if (avgQueue >= maxThreshold)
            probability = 1;
        else
            probability = maxProbability *
                (avgQueue - minThreshold) /
                (maxThreshold - minThreshold);

        float randomValue = (float)rand() / RAND_MAX;

        if (randomValue < probability)
            cout << "Packet dropped";
        else if (queue + packet > maxQueue)
            cout << "Packet dropped - Queue full";
        else
        {
            queue += packet;
            cout << "Packet accepted";
        }

        cout << "\nCurrent queue size: " << queue << endl;

        if (queue > 0)
            queue--;
    }

    return 0;
}

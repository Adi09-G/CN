#include <iostream>
#include <fstream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
using namespace std;

int main()
{
    int s, c;
    char filename[100], buffer[1000];

    s = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&server, sizeof(server));
    listen(s, 5);
    cout << "Waiting for client..." << endl;

    c = accept(s, NULL, NULL);
    recv(c, filename, sizeof(filename), 0);

    ifstream file(filename);
    if (!file)
    {
        strcpy(buffer, "File not found");
        send(c, buffer, strlen(buffer) + 1, 0);
    }
    else
    {
        while (file.getline(buffer, 1000))
        {
            send(c, buffer, strlen(buffer) + 1, 0);
        }

        strcpy(buffer, "END");
        send(c, buffer, strlen(buffer) + 1, 0);

        file.close();
    }

    close(c);
    close(s);

    return 0;
}

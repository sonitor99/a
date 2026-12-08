#include <iostream>
#include <string>
#include <fstream>
#include <WinSock2.h>
#include <WS2tcpip.h>
using namespace std;

int main(){
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET server = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(5000);
    address.sin_addr.s_addr = inet_addr("127.0.0.1");

    if(bind(server, (sockaddr*)&address, sizeof(address)) == SOCKET_ERROR){
        cout << "\nBinding failed.";
        closesocket(server);
        WSACleanup();
        return 1;
    }

    listen(server, 1);
    cout << "\nWaiting for client on TCP port 5000...";

    SOCKET client = accept(server, NULL, NULL);
    cout << "\nClient connected!";

    char buffer[1024];
    int msg = recv(client, buffer, sizeof(buffer), 0);
    if(msg>0) cout <<"\nClient says: " << string(buffer, msg);

    string hello = "Hello from the server!";
    send(client, hello.c_str(), hello.length(), 0);

    ofstream file("received.txt", ios::binary);
    while((msg = recv(client, buffer, sizeof(buffer), 0)) > 0){
        file.write(buffer, msg);
    }

    file.close();
    cout << "\nFile received and written as received.txt!";

    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}
#include <iostream>
#include <string>
#include <WinSock2.h>
#include <WS2tcpip.h>
using namespace std;

int main(){
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if(connect(sock, (sockaddr*)&server, sizeof(server)) == SOCKET_ERROR){
        cout << "\nConnection failed";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    string hello = "Hello from the client!";
    send(sock, hello.c_str(), hello.length(), 0);
    cout << "\nSent to server: " << hello;

    char buffer[100];
    int msg = recv(sock, buffer, sizeof(buffer), 0);
    if(msg > 0) cout << "\nServer says: " << string(buffer, msg);

    closesocket(sock);
    WSACleanup();

    return 0;
}
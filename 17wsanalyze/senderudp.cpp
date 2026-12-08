#include <iostream>
#include <string>
#include <WinSock2.h>
#include <WS2tcpip.h>
using namespace std;

int main(){
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    sockaddr_in receiver{};
    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(5000);
    receiver.sin_addr.s_addr = inet_addr("127.0.0.1");

    if(sock == INVALID_SOCKET){
        cout << "\nSocket creation failed!";
        WSACleanup();
        return 1;
    }

    string hello = "Hello from the sender!";
    sendto(sock, hello.c_str(), hello.length(), 0, (sockaddr*)&receiver, sizeof(receiver));
    cout << "\nSent to receiver: " << hello;

    char buffer[100];
    sockaddr_in from{};
    int fromsize = sizeof(from);
    int msg = recvfrom(sock, buffer, sizeof(buffer), 0, (sockaddr*)&from, &fromsize);
    if(msg>0) cout << "\nReceived from receiver: " << string(buffer, msg);

    closesocket(sock);
    WSACleanup();
    return 0;
}
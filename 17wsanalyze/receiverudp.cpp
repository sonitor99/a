#include <iostream>
#include <string>
#include <WinSock2.h>
#include <WS2tcpip.h>
using namespace std;

int main(){
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(5000);
    address.sin_addr.s_addr = inet_addr("127.0.0.1");

    if(bind(sock, (sockaddr*)&address, sizeof(address)) == SOCKET_ERROR){
        cout << "\nBinding failed!";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    cout << "\nWaiting for sender on UDP port 5000...";

    char buffer[100];
    sockaddr_in sender{};
    int sendersize = sizeof(sender);
    int msg = recvfrom(sock, buffer, sizeof(buffer), 0, (sockaddr*)&sender, &sendersize);
    if(msg>0) cout << "\nReceived from sender: " << string(buffer, msg);

    string hello = "Hello from the receiver!";
    sendto(sock, hello.c_str(), hello.length(), 0, (sockaddr*)&sender, sendersize);
    cout << "\nSent to sender: " << hello;

    closesocket(sock);
    WSACleanup();
    return 0;
}
#include <iostream>
#include <string>
#include <thread>
#include <WinSock2.h>
#include <WS2tcpip.h>
using namespace std;

void receivemsgs(SOCKET sock){
    char buffer[1024];
    int msg;

    while((msg = recv(sock, buffer, sizeof(buffer), 0)) > 0){
        cout << "\n\nServer: " << string(buffer,msg) << "\nYou: ";
        cout.flush();
    }
}

int main(){
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if(connect(sock, (sockaddr*)&server, sizeof(server)) == SOCKET_ERROR){
        cout << "\nConnection failed.";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    cout << "\nConnected to server! Type \"/exit\" to quit chat.\n";

    thread t(receivemsgs, sock);

    string message;
    while(true){
        cout << "You: ";
        getline(cin, message);

        if(message == "/exit"){
            cout << "\n\nYou have left the chat.";
            break;
        }

        if(send(sock, message.c_str(), message.length(), 0) == SOCKET_ERROR){
            cout << "\n\nSending failed.";
            break;
        }
    }

    shutdown(sock, SD_SEND);
    t.join();

    closesocket(sock);
    WSACleanup();

    return 0;
}
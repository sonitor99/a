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
        cout << "\n\nClient: " << string(buffer,msg) << "\nYou: ";
        cout.flush();
    }
}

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
    cout << "\nConnected to client! Type \"/exit\" to quit chat.\n";

    thread t(receivemsgs, client);

    string message;
    while(true){
        cout << "You: ";
        getline(cin, message);

        if(message == "/exit"){
            cout << "\n\nYou have left the chat.";
            break;
        }

        if(send(client, message.c_str(), message.length(), 0) == SOCKET_ERROR){
            cout << "\n\nSending failed.";
            break;
        }
    }

    shutdown(client, SD_SEND);
    t.join();

    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}
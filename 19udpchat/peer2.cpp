#include <iostream>
#include <string>
#include <thread>
#include <atomic>
#include <WinSock2.h>
#include <WS2tcpip.h>
using namespace std;

void receivemsgs(SOCKET sock, atomic<bool>& running){
    char buffer[1024];
    int msg;

    while(running){
        sockaddr_in sender{};
        int sendersize = sizeof(sender);

        msg = recvfrom(sock, buffer, sizeof(buffer), 0, (sockaddr*)&sender, &sendersize);

        if(msg>0){
            string message(buffer, msg);
            if(message == "/exit"){
                cout << "\nPeer 1 left the chat.";
                running = false;
                break;
            }

            cout << "\nPeer 1: " << message << "\nYou: ";
        }
    }
}

int main(){
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(5001);
    address.sin_addr.s_addr = inet_addr("127.0.0.1");

    if(bind(sock, (sockaddr*)&address, sizeof(address)) == SOCKET_ERROR){
        cout << "\nBinding failed.";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    sockaddr_in peer{};
    peer.sin_family = AF_INET;
    peer.sin_port = htons(5000);
    peer.sin_addr.s_addr = inet_addr("127.0.0.1");

    DWORD timeout = 2000;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (char*)&timeout, sizeof(timeout));

    atomic<bool> running(true);
    thread t(receivemsgs, sock, ref(running));

    cout << "\nPeer 2 ready! Type \"/exit\" to quit chat.\n";

    string message;
    while(running){
        cout << "You: ";
        getline(cin, message);

        if(!running) break;
        if(message.empty()) continue;

        sendto(sock, message.c_str(), message.length(), 0, (sockaddr*)&peer, sizeof(peer));

        if(message == "/exit"){
            cout << "\n\nYou have left the chat.";
            break;
        }
    }

    running = false;
    t.join();

    closesocket(sock);
    WSACleanup();

    return 0;
}
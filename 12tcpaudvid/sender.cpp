#include <iostream>
#include <string>
#include <fstream>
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
        cout << "\nConnection failed.";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    string filename;
    cout << "\nEnter the name of the audio/video file: ";
    cin >> filename;

    ifstream file(filename, ios::binary);
    if(!file){
        cout << "\nFile does not exist.";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    char buffer[1024];
    bool success = true;

    while(file){
        file.read(buffer, sizeof(buffer));
        int msg = file.gcount();

        int sent = 0;
        while(sent < msg){
            int n = send(sock, buffer+sent, msg-sent, 0);
            if(n<=0){
                success = false;
                break;
            }
            sent += n;
        }

        if(!success) break;
    }

    file.close();
    shutdown(sock, SD_SEND);

    if(success) cout << "\nFile sent successfully";
    else cout << "\nFile transfer failed.";

    closesocket(sock);
    WSACleanup();

    return 0;
}
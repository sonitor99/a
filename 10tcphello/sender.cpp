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

    string hello = "Hello from the client!";
    send(sock, hello.c_str(), hello.length(), 0);

    char buffer[1024];
    int msg = recv(sock, buffer, sizeof(buffer), 0);
    if(msg > 0) cout << "\nServer says: " << string(buffer, msg);

    string filename;
    cout << "\nEnter filename: ";
    cin >> filename;

    ifstream file(filename, ios::binary);
    if(!file){
        cout << "\nFile not found.";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    while(file){
        file.read(buffer, sizeof(buffer));
        int bytes = file.gcount();

        send(sock, buffer, bytes, 0);
    }
    file.close();

    shutdown(sock, SD_SEND);

    cout << "\nFile sent successfully.";

    closesocket(sock);
    WSACleanup();

    return 0;
}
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
    cout << "\nConnected to client.";

    string filename = "received";
    string filetype;
    cout << "\nEnter the type of file (.mp4 or .mp3): ";
    cin >> filetype;
    if(filetype != ".mp4" && filetype != ".mp3"){
        cout << "\nInvalid file type.";
        closesocket(server);
        WSACleanup();
        return 1;
    }

    filename = filename + filetype;
    ofstream file(filename, ios::binary);

    char buffer[1024];
    int msg;

    while((msg = recv(client, buffer, sizeof(buffer), 0)) > 0) file.write(buffer, msg);
    file.close();

    if(msg == SOCKET_ERROR) cout << "\nFile transfer failed.";
    else cout << "\nFile received successfully as " << filename;

    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}
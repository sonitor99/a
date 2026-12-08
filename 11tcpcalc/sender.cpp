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
        cout << "\nConnection failed.";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    string op;
    double a, b = 0;

    cout << "\nEnter an operation to perform (+, -, *, /, sin, cos, tan): ";
    cin >> op;
    cout << "Enter the first operand: ";
    cin >> a;
    if((op!="sin") && (op!="cos") && (op!="tan")){
        cout << "Enter the second operand: ";
        cin >> b;
    }

    string request = op + "|" + to_string(a) + "|" + to_string(b);
    send(sock, request.c_str(), request.length(), 0);

    char buffer[1024];
    int msg = recv(sock, buffer, sizeof(buffer), 0);
    if(msg>0) cout << "\nServer result: " << string(buffer, msg);

    closesocket(sock);
    WSACleanup();

    return 0;
}
#include <iostream>
#include <string>
#include <cmath>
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
    cout << "\nWaiting for client at TCP port 5000...";

    SOCKET client = accept(server, NULL, NULL);
    cout << "\nConnected to client!";

    char buffer[100];
    int msg = recv(client, buffer, sizeof(buffer), 0);

    if(msg>0){
        string request(buffer, msg);

        size_t p1 = request.find('|');
        size_t p2 = request.find('|', p1+1);

        string op = request.substr(0, p1);
        double a = stod(request.substr(p1+1, p2-p1-1));
        double b = stod(request.substr(p2+1));

        double result = 0;
        string response;

        if(op == "+") result = a+b;
        else if(op == "-") result = a-b;
        else if(op == "*") result = a*b;
        else if(op == "/"){
            if(b==0) response = "Division by 0 is not possible.";
            else result = a/b;
        } 
        else if(op == "sin") result = sin(a * 3.14159/180);
        else if(op == "cos") result = cos(a * 3.14159/180);
        else if(op == "tan") result = tan(a * 3.14159/180);
        else response = "Invalid operation.";

        if(response.empty()) response = to_string(result);
        send(client, response.c_str(), response.length(), 0);
        cout << "\nResult sent: " << response;
    }

    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}
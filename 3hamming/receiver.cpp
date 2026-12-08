#include <iostream>
#include <vector>
#include <string>
#include <winsock2.h>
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

    //binding
    if(bind(sock, (sockaddr*)&address, sizeof(address)) == SOCKET_ERROR){
        cout << "\nBind failed!";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    cout << "\nWaiting on UDP port 5000...";

    //receiver
    char buffer[100];
    sockaddr_in sender{};
    int sendersize = sizeof(sender);
    
    int bytes = recvfrom(sock, buffer, sizeof(buffer), 0, (sockaddr*)&sender, &sendersize);
    if(bytes < 0){
        cout << "\nReceiver failed!";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    string errorcode(buffer, bytes);
    cout << "\n\nReceived codeword: " << errorcode;

    int n = errorcode.length();
    vector<int> code(n+1, 0);
    for(int i = 1; i<=n; i++) code[i] = errorcode[i-1] - '0';

    //checking for error
    vector<int> c1, c2, c3, c4;
    for(int i = 0; i<=errorcode.size(); i++){
        if(i & 1) c4.push_back(i);
        if(i & 2) c3.push_back(i);
        if(i & 4) c2.push_back(i);
        if(i & 8) c1.push_back(i);
    }

    int r1 = 0, r2 = 0, r3 = 0, r4 = 0;
    for(int c:c4) r1 += code[c]; 
    for(int c:c3) r2 += code[c];
    for(int c:c2) r3 += code[c];
    for(int c:c1) r4 += code[c];
    r1 %= 2, r2 %= 2, r3 %= 2, r4 %= 2;
    int errorpos = (r4<<3) + (r3<<2) + (r2<<1) + r1;

    if(errorpos == 0){
        cout << "\n\nNo error detected!";
    }
    else {
        code[errorpos] = (code[errorpos] == 0)?1:0;
        cout << "\n\nCorrupted bit: " << errorpos;
    }

    string codeword = "", data = "";
    for(int i = 1; i<=n; i++) codeword += code[i] + '0';
    for(int i = 1; i<=n; i++){
        if(i == 1 || i == 2 || i == 4 || i == 8) continue;
        else data += code[i] + '0';
    }

    cout << "\nError-free codeword: " << codeword;
    cout << "\nOriginal data: " << data;
    char ch = static_cast<char>(stoi(data, nullptr, 2));
    cout << "\nRecovered ASCII character: " << ch;

    string reply = "Corrected data: " + data;

    sendto(sock, reply.c_str(), (int)reply.size(), 0, (sockaddr*)&sender, sendersize);
    closesocket(sock);
    WSACleanup();

    return 0;
}
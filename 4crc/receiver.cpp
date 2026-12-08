#include <iostream>
#include <WinSock2.h>
#include <WS2tcpip.h>
using namespace std;

string xorStrings(const string& a, const string& b){
    string result = a;
    for (size_t i = 0; i < a.length(); ++i) {
        result[i] = (a[i] == b[i]) ? '0' : '1';
    }
    return result;
}

string mod2(string sender, const string& genpol){
    for (size_t i = 0; i <= sender.length() - genpol.length(); ++i) {
        if (sender[i] == '1') {
            sender.replace(i, genpol.length(), xorStrings(sender.substr(i, genpol.length()), genpol));
        }
    }

    return sender.substr(sender.length() - genpol.length() + 1);
}

int main(){
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(5000);
    address.sin_addr.s_addr = inet_addr("127.0.0.1");

    if(bind(sock, (sockaddr*)&address, sizeof(address)) == SOCKET_ERROR){
        cout << "\nBind failed!";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    cout << "\nListening on UDP port 5000...";

    char buffer[100];
    sockaddr_in sender{};
    int sendersize = sizeof(sender);

    int msg = recvfrom(sock, buffer, sizeof(buffer), 0, (sockaddr*)&sender, &sendersize);
    if(msg<0){
        cout << "\nReceiver failed!";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    string message(buffer, msg);
    int pos = message.find('|');
    string dataword = message.substr(0, pos);
    string genpol = message.substr(pos+1);

    cout << "\nReceived dataword: " << dataword;
    cout << "\nGenerator polynomial: " << genpol;

    string remainder = mod2(dataword, genpol);
    cout << "\n\nRemainder after modulo-2 division at receiver's end: " << remainder;

    string reply;
    if (remainder.find('1') == string::npos) {
        reply = "No errors detected.";
    } else {
        reply = "Error detected.";
    }

    cout << endl << reply;

    sendto(sock, reply.c_str(), (int)reply.size(), 0, (sockaddr*)&sender, sendersize);
    closesocket(sock);
    WSACleanup();

    closesocket(sock);
    WSACleanup();

    return 0;
}
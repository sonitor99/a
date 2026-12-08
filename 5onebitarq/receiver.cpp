#include <iostream>
#include <string>
#include <WinSock2.h>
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

    DWORD timeout = 2000;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (char*)&timeout, sizeof(timeout));

    if(bind(sock, (sockaddr*)&address, sizeof(address)) == SOCKET_ERROR){
        cout << "\nBinding failed!";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    cout << "\nListening on UDP port 5000...";

    int expected = 0;
    bool droponce = true;
    string received = "";

    while(true){
        char buffer[100];
        sockaddr_in sender{};
        int sendersize = sizeof(sender);

        int msg = recvfrom(sock, buffer, sizeof(buffer), 0, (sockaddr*)&sender, &sendersize);

        if(msg <= 0) continue;

        string frame(buffer, msg);
        if(frame == "END") break;
        if (frame.size() < 3 || frame[1] != '|' || (frame[0] != '0' && frame[0] != '1')) continue;

        int seq = frame[0] - '0';
        char ch = frame[2];

        if(expected == seq){
            received += ch;
            cout << "\nReceived Frame " << seq << ": " << ch;
            expected = 1 - expected;
        }
        else{
            cout << "\nDuplicate Frame " << seq << " ignored";
        }

        string ack = "ACK" + to_string(seq);

        // simulate losing ACK for the first frame
        if (droponce) {
            cout << "\nSimulating lost ACK" << seq << '\n';
            droponce = false;
            continue;
        }

        sendto(sock, ack.c_str(), (int)ack.length(), 0, (sockaddr*)&sender, sendersize);

        cout << "\nSent " << ack << '\n';
    }

    cout << "\n\nComplete received data: " << received << '\n';

    closesocket(sock);
    WSACleanup();
    return 0;
}
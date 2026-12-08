#include <iostream>
#include <string>
#include <map>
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

    if(bind(sock, (sockaddr*)&address, sizeof(address)) == SOCKET_ERROR){
        cout << "\nBinding failed.";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    cout << "\nListening on UDP port 5000...";

    int expected = 0;
    map<int, char> bufferframes;
    string received;

    while(true){
        char buffer[100];
        sockaddr_in sender{};
        int sendersize = sizeof(sender);

        int msg = recvfrom(sock, buffer, sizeof(buffer), 0, (sockaddr*)&sender, &sendersize);
        if(msg <= 0) continue;

        string frame(buffer, msg);
        if(frame == "END") break;

        size_t pos = frame.find('|');
        if(pos == string::npos) continue;

        int seq = stoi(frame.substr(0,pos));
        char ch = frame[pos+1];

        if(seq >= expected){
            if(bufferframes.find(seq) == bufferframes.end()){
                bufferframes[seq] = ch;
                cout << "\nBuffered frame " << seq << ": " << ch;
            }
        }
        else cout << "\nDuplicate frame " << seq;

        string ack = "ACK" + to_string(seq);
        sendto(sock, ack.c_str(), ack.length(), 0, (sockaddr*)&sender, sendersize);
        cout << "\nSent " << ack;

        //deliver all available frames
        while(bufferframes.count(expected)){
            received += bufferframes[expected];
            bufferframes.erase(expected);
            cout << "\nDelivered frame " << expected;
            expected++;
        }
    }

    cout << "\nReceived data: " << received;

    closesocket(sock);
    WSACleanup();

    return 0;
}
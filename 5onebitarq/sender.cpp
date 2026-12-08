#include <iostream>
#include <string>
#include <WinSock2.h>
#include <WS2tcpip.h>
using namespace std;

int main(){
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    sockaddr_in receiver{};
    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(5000);
    receiver.sin_addr.s_addr = inet_addr("127.0.0.1");

    DWORD timeout = 2000;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (char*)&timeout, sizeof(timeout));

    string data;
    cout << "\nEnter data to send: ";
    cin >> data;
    int seq = 0;

    for(char ch:data){
        string frame = to_string(seq) + "|" + ch;

        while(true){
            sendto(sock, frame.c_str(), frame.length(), 0, (sockaddr*)&receiver, sizeof(receiver));
            cout << "\nSent frame " << seq << ": " << ch;

            char buffer[100];
            sockaddr_in from{};
            int fromsize = sizeof(from);

            int msg = recvfrom(sock, buffer, sizeof(buffer), 0, (sockaddr*)&from, &fromsize);
            if(msg>0){
                string ack(buffer,msg);

                if(ack == "ACK"+to_string(seq)){
                    cout << "\nReceived " << ack << endl;
                    seq = 1-seq;
                    break;
                }
            }

            cout << "\nTimeout or invalid acknowledgement! Retransmitting...";
        }
    }

    string end = "END";
    sendto(sock, end.c_str(), end.length(), 0, (sockaddr*)&receiver, sizeof(receiver));

    closesocket(sock);
    WSACleanup();
    return 0;
}
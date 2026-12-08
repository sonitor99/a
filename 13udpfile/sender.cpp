#include <iostream>
#include <string>
#include <fstream>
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

    string filename;
    cout << "\nEnter the name of the script/text/audio/video file: ";
    cin >> filename;

    ifstream file(filename, ios::binary);
    if(!file){
        cout << "\nFile does not exist.";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    char buffer[1024];
    int seq = 0;
    bool success = true;

    while(true){
        file.read(buffer, sizeof(buffer));
        int msg = file.gcount();

        string packet;
        if(msg > 0) packet = "D|" + to_string(seq) + "|" + string(buffer, msg);
        else packet = "E|" + to_string(seq);

        bool acknowledged = false;

        for(int i = 0; i<5; i++){
            int sent = sendto(sock, packet.c_str(), packet.length(), 0, (sockaddr*)&receiver, sizeof(receiver));
            if(sent == SOCKET_ERROR) break;

            char acks[100];
            sockaddr_in from{};
            int fromsize = sizeof(from);

            int msg2 = recvfrom(sock, acks, sizeof(acks), 0, (sockaddr*)&from, &fromsize);
            if(msg2 > 0){
                string frame(acks, msg2);
                if(frame == "ACK"+to_string(seq)){
                    acknowledged = true;
                    break;
                }
            }

            cout << "\nTimeout! Retransmitting frame " << seq;
        }

        if(!acknowledged){
            cout << "\nTransfer failed at packet " << seq;
            success = false;
            break;
        }

        if(msg == 0) break;

        cout << "\nSent packet " << seq << "(" << msg << " bytes)";
        seq++;
    }

    file.close();

    if(success) cout << "\nFile sent successfully";
    else cout << "\nFile transfer failed.";

    closesocket(sock);
    WSACleanup();

    return 0;
}
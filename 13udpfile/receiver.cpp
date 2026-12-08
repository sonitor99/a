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

    string filename = "received";
    string filetype;
    cout << "\nEnter the type of file (.py, .txt, .mp4 or .mp3): ";
    cin >> filetype;
    if(filetype != ".mp4" && filetype != ".mp3" && filetype != ".py" && filetype != ".txt"){
        cout << "\nInvalid file type.";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    filename = filename + filetype;
    ofstream file(filename, ios::binary);

    cout << "\nListening on UDP port 5000...";

    char buffer[1100];
    int expected = 0;

    while(true){
        sockaddr_in sender{};
        int sendersize = sizeof(sender);

        int msg = recvfrom(sock, buffer, sizeof(buffer), 0, (sockaddr*)&sender, &sendersize);
        if(msg <= 0) continue;

        string packet(buffer, msg);
        if(packet.size() < 3 || packet[1] != '|') continue;

        size_t pos = packet.find('|', 2);
        int seq = 0;

        if(packet[0] == 'E') seq = stoi(packet.substr(2));
        else if(packet[0] == 'D' && pos != string::npos){
            seq = stoi(packet.substr(2, pos-2));

            if(seq == expected){
                string data = packet.substr(pos+1);
                file.write(data.data(), data.size());
                cout << "\nReceived packet " << seq;
                expected++;
            }
            else cout << "\nDuplicate/out-of-order packet " << seq;
        }
        else continue;

        if(seq <= expected){
            string ack = "ACK" + to_string(seq);
            sendto(sock, ack.c_str(), ack.length(), 0, (sockaddr*)&sender, sendersize);
        }

        if(packet[0] == 'E' && seq == expected) break;
    }

    file.close();
    cout << "\nFile saved as " << filename;

    closesocket(sock);
    WSACleanup();

    return 0;
}
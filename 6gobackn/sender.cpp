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
    int windowsize;

    cout << "\nEnter the data to be transmitted: ";
    cin >> data;
    cout << "Enter the size of the window: ";
    cin >> windowsize;

    int n = data.length();
    if(windowsize < 1 || windowsize > n){
        cout << "\nInvalid window size.";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    int base = 0, nextseq = 0, dropframe3 = 1; //to simulate a frame being dropped
    while(base<n){
        while(nextseq < min((base+windowsize), n)){
            string frame = to_string(nextseq) + "|" + data[nextseq];

            if(nextseq == 3 && dropframe3){
                cout << "\nSimulating loss of frame 3.";
                dropframe3 = 0;
            }
            else{
                sendto(sock, frame.c_str(), frame.length(), 0, (sockaddr*)&receiver, sizeof(receiver));
                cout << "\nSent frame " << nextseq << ": " << data[nextseq];
            }

            nextseq++;
        }

        char buffer[100];
        sockaddr_in from{};
        int fromsize = sizeof(from);

        int msg = recvfrom(sock, buffer, sizeof(buffer), 0, (sockaddr*)&from, &fromsize);
        if(msg>0){
            string ack(buffer,msg);

            int acknum = stoi(ack.substr(3));
            if(acknum > base && acknum <= nextseq){
                base = acknum;
                cout << "\nReceived " << ack << " | Window base: " << base;
            }
            else cout << "\nInvalid ACK received!";
        }
        else{
            cout << "\nTimeout! Retransmitting from frame " << base;
            nextseq = base;
        }
    }

    string end = "END";
    sendto(sock, end.c_str(), end.length(), 0, (sockaddr*)&receiver, sizeof(receiver));

    closesocket(sock);
    WSACleanup();

    return 0;
}
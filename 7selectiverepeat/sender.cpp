#include <iostream>
#include <string>
#include <vector>
#include <chrono>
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

    DWORD timeout = 100; //socket waiting time (short cus we need to check multiple frame timers regularly)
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

    int base = 0, nextseq = 0, dropframe4 = 1;
    vector<bool> acks(n, false);
    vector<chrono::steady_clock::time_point> senttime(n);
    const int TIMEOUT_MS = 2000; //frame retransmission timeout

    while(base<n){
        while(nextseq < min(base+windowsize, n)){
            string frame = to_string(nextseq) + "|" + data[nextseq];
            
            if(nextseq == 4 && dropframe4){
                cout << "\nSimulating loss of frame 4.";
                dropframe4 = 0;
            }
            else{
                sendto(sock, frame.c_str(), frame.length(), 0, (sockaddr*)&receiver, sizeof(receiver));
                cout << "\nSent frame " << nextseq << ": " << data[nextseq];
            }

            senttime[nextseq] = chrono::steady_clock::now();
            nextseq++;
        }

        char buffer[100];
        sockaddr_in from{};
        int fromsize = sizeof(from);

        int msg = recvfrom(sock, buffer, sizeof(buffer), 0, (sockaddr*)&from, &fromsize);
        if(msg>0){
            string ack(buffer, msg);
            int ackno = stoi(ack.substr(3));

            if(ackno >= base && ackno < nextseq){
                acks[ackno] = true;
                cout << "\nReceived " << ack;
                while(base < n && acks[base]) base++;
            }
        }

        for(int i = base; i<nextseq; i++){
            if(!acks[i]){
                auto elapsed = chrono::duration_cast<chrono::milliseconds>(
                    chrono::steady_clock::now() - senttime[i]
                ).count();

                if(elapsed > TIMEOUT_MS){
                    cout << "\nTimeout for frame " << i << ". Retransmitting...";
                    string frame = to_string(i) + "|" + data[i];
                    sendto(sock, frame.c_str(), frame.length(), 0, (sockaddr*)&receiver, sizeof(receiver));
                    senttime[i] = chrono::steady_clock::now();
                }
            }
        }
    }

    string end = "END";
    sendto(sock, end.c_str(), end.length(), 0, (sockaddr*)&receiver, sizeof(receiver));

    closesocket(sock);
    WSACleanup();

    return 0;
}
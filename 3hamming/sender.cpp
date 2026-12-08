#include <iostream>
#include <vector>
#include <string>
#include <WinSock2.h>
#include <ws2tcpip.h>
#include <bitset>
using namespace std;

vector<int> c1, c2, c3, c4;

string generate(vector<int> &code, string data, int n){
    int j = 0;
    for(int i = 1; i<code.size(); i++){
        if(i == 1 || i == 2 || i == 4 || i == 8) continue;
        else{
            code[i] = data[j]-48;
            j++;
        }
    }

    for(int i = 0; i<=n; i++){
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
    code[1] = r1, code[2] = r2, code[4] = r3, code[8] = r4;

    string hamcode = "";
    for(int i = 1; i<code.size(); i++) hamcode += code[i]+48;

    return hamcode;
}

int main(){
    //initialize winsock
    WSADATA wsa;
    if(WSAStartup(MAKEWORD(2,2), &wsa) != 0){
        cout << "\nWinsock initialization failed!";
        return 1;
    }

    string data;
    int m, r, n;

    char ch;
    cout << "\nEnter an ASCII character: ";
    cin >> ch;

    data = bitset<8>(static_cast<unsigned char>(ch)).to_string();

    cout << "\n8-bit ASCII binary: " << data;

    m = data.length();
    r = 0;
    while ((1 << r) < m + r + 1)
        r++;
    n = m + r;

    cout << "\nLength of data (m) = " << m;
    cout << "\nNumber of parity bits (r) = " << r;
    cout << "\nLength of code (n) = " << n;

    vector<int> code(n+1, 0);
    string hamcode = generate(code, data, n);
    cout << "\n\nError-free Hamming Code: " << hamcode;

    int pos;
    string errorcode = hamcode;
    cout << "\n\nSelect position to introduce a single-bit error (1-" << n << "): ";
    cin >> pos;

    if (pos < 1 || pos > n) {
        cout << "Invalid error position!";
        WSACleanup();
        return 1;
    }

    errorcode[pos-1] = (errorcode[pos-1] == '0')?'1':'0';
    cout << "\nHamming Code with error: " << errorcode;

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    sockaddr_in receiver{};
    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(5000);
    receiver.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (sock == INVALID_SOCKET) {
        cout << "\nSocket creation failed!";
        WSACleanup();
        return 1;
    }

    int sent = sendto(sock, errorcode.c_str(), (int)errorcode.length(),
                      0, (sockaddr*)&receiver, sizeof(receiver));

    if (sent == SOCKET_ERROR)
        cout << "\nSending failed!";
    else
        cout << "\nCode with error sent to receiver!";

    closesocket(sock);
    WSACleanup();
    return 0;
}

//compile: g++ sender.cpp -o sender.exe -lws2_32
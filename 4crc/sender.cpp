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

    string sender, genpol, padded, transmitted, remainder;
    cout << "Enter the sender's data (binary string): ";
    cin >> sender;
    cout << "Enter the generator polynomial (binary string): ";
    cin >> genpol;

    cout << "\nLength of generator polynomial = " << genpol.length();
    padded = sender;
    for(int i = 0; i<genpol.length()-1; i++) padded.push_back('0');
    cout << "\nPadded data: " << padded;

    cout << "\n\nChecksum after modulo-2 division: " << mod2(padded, genpol);
    transmitted = sender.substr(0, padded.length()-genpol.length()+1) + mod2(padded,genpol);
    cout << "\nAugmented dataword: " <<  transmitted;

    int errorpos;
    cout << "\nEnter bit position to corrupt (0 for no error): ";
    cin >> errorpos;

    if(errorpos >= 1 && errorpos <= transmitted.length()){
        transmitted[errorpos-1] = (transmitted[errorpos-1] == '0') ? '1' : '0';
    }

    cout << "\nCodeword after error: " << transmitted;

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    sockaddr_in receiver{};
    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(5000);
    receiver.sin_addr.s_addr = inet_addr("127.0.0.1");

    if(sock == INVALID_SOCKET){
        cout << "\nSocket creation failed!";
        WSACleanup();
        return 1;
    }

    string message = transmitted + "|" + genpol; 

    int sent = sendto(sock, message.c_str(), message.length(), 0, (sockaddr*)&receiver, sizeof(receiver));
    if(sent == SOCKET_ERROR){
        cout << "\nSending failed!";
    }
    else cout << "\nAugmented dataword and generator polynomial sent to receiver!";

    closesocket(sock);
    WSACleanup();

    return 0;
}
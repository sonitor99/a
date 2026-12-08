#include <iostream>
#include <string>
#include <vector>
using namespace std;

void print(const string& bits, vector<vector<char>> &rows){
    cout << "\n\n    ";
    for(char b:bits) cout << " " << b << "  ";

    for(int i = 0; i<rows.size(); i++){
        cout << endl;

        switch(i){
            case 0: cout << "+V |"; break;
            case 1: cout << "   |"; break;
            case 2: cout << "0V |"; break;
            case 3: cout << "   |"; break;
            case 4: cout << "-V |"; break;

        }

        for(int j = 0; j<rows[0].size(); j++){
            cout << rows[i][j];
        }
    }
}

void unipolar(const string& bits, vector<vector<char>> rows){
    for(int i = 0; i<bits.length(); i++){
        int start = i*4;
        
        int lvl = (bits[i] == '1')?0:2;
        for(int j = 0; j<3; j++) rows[lvl][start+j] = '-';

        if(i<bits.length()-1 && (bits[i+1] == bits[i])) rows[lvl][start+3] = '+';
        else{
            rows[0][start+3] = '+';
            rows[2][start+3] = '+';
            rows[1][start+3] = '|';
        }
    }
    
    print(bits, rows);
}

void nrzl(const string& bits, vector<vector<char>> rows){
    for(int i = 0; i<bits.length(); i++){
        int start = i*4;
        
        int lvl = (bits[i] == '1')?4:0;
        for(int j = 0; j<3; j++) rows[lvl][start+j] = '-';

        if(i<bits.length()-1 && bits[i+1] == bits[i]) rows[lvl][start+3] = '+';
        else{
            rows[0][start+3] = '+';
            rows[4][start+3] = '+';
            rows[1][start+3] = '|', rows[2][start+3] = '|', rows[3][start+3] = '|';
        }
    }
    
    print(bits, rows);
}

void nrzi(const string& bits, vector<vector<char>> rows){
    int lvl = 0;
    for(int i = 0; i<bits.length(); i++){
        int start = i*4;
        
        for(int j = 0; j<3; j++) rows[lvl][start+j] = '-';

        if(i<bits.length()-1 && bits[i+1] == '0') rows[lvl][start+3] = '+';
        else{
            rows[0][start+3] = '+';
            rows[4][start+3] = '+';
            rows[1][start+3] = '|', rows[2][start+3] = '|', rows[3][start+3] = '|';
            lvl = (lvl == 0)?4:0;
        }
    }
    
    print(bits, rows);
}

void bipolar(const string& bits, vector<vector<char>> rows){
    int lvl1 = 0, prev = 2; //prev = previous coltage lvl
    for(int i = 0; i<bits.length(); i++){
        int start = i*4;
        
        int lvl = (bits[i] == '0')?2:lvl1;
        for(int j = 0; j<3; j++) rows[lvl][start+j] = '-';

        if(i>0){
            int pos = start - 1; //drawin line from prev bit so
            if(prev == lvl) rows[lvl][pos] = '+'; // consecutive 0s
            else{
                for(int j = min(prev,lvl); j<=max(prev,lvl); j++){
                    rows[j][pos] = (j == lvl || j == prev)?'+':'|';
                }
            }
        }

        prev = lvl;
        if(bits[i] == '1') lvl1 = (lvl1 == 0)?4:0;
    }
    
    print(bits, rows);
}

void manchester(const string& bits, vector<vector<char>> rows){
    for(int i = 0; i<bits.length(); i++){
        int start = i*4;
        
        if(bits[i] == '1') rows[4][start] = '-', rows[0][start+2] = '-';
        else rows[0][start] = '-', rows[4][start+2] = '-';
        for(int j = 0; j < 5; j++) rows[j][start+1] = (j == 0 || j == 4)?'+':'|'; 

        if(i<bits.length()-1){
            if(bits[i+1] != bits[i]){
                if(bits[i] == '0') rows[4][start+3] = '+';
                else rows[0][start+3] = '+';
            }
            else{
                rows[0][start+3] = '+';
                rows[4][start+3] = '+';
                rows[1][start+3] = '|', rows[2][start+3] = '|', rows[3][start+3] = '|';
            }
        }
    }
    
    print(bits, rows);
}

void diffman(const string& bits, vector<vector<char>> rows){
    int lvl = 4;
    for(int i = 0; i<bits.length(); i++){
        int start = i*4;

        if(bits[i] == '0') lvl = (lvl == 0)?4:0;
        
        rows[lvl][start] = '-';
        for(int j = 0; j<5; j++) rows[j][start+1] = (j==0 || j==4)?'+':'|';
        lvl = (lvl == 0)?4:0;
        rows[lvl][start+2] = '-';

        if(i < bits.length()-1){
            if(bits[i+1] != '0') rows[lvl][start+3] = '+';
            else{
                for(int j = 0; j<5; j++) rows[j][start+3] = (j==0 || j==4)?'+':'|';
            }
        }
    }
    
    print(bits, rows);
}

int main(){
    string bits;
    cout << "\nEnter the bit string to be encoded: ";
    cin >> bits;

    vector<vector<char>> rows(5, vector<char>(4*bits.length()-1,' '));

    cout << "\n\nUnipolar NRZ (0 = 0V, 1 = +V): ";
    unipolar(bits, rows);
    cout << "\n\n\nPolar NRZ-L (0 = +V, 1 = -V): ";
    nrzl(bits, rows);
    cout << "\n\n\nPolar NRZ-I (0 = no transition, 1 = transition): ";
    nrzi(bits, rows);
    cout << "\n\n\nBipolar AMI (0 = 0V, 1 = alternating +V/-V): ";
    bipolar(bits, rows);
    cout << "\n\n\nManchester (0 = high to low, 1 = low to high): ";
    manchester(bits, rows);
    cout << "\n\n\nDifferential Manchester (0 = transition + low to high/high to low, 1 = high to low/low to high): ";
    diffman(bits, rows);

    return 0;
}
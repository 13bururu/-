#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;


//1 таблицп
string R[] = {
    "program", //1
    "var",     //2
    "begin",    //3
    "end", //4
    "if", //5
    "then", //6
    "else", //7
    "for", //8
    "to",//9
    "do",//10
    "while",//11 
    "read",//12
    "write",//13
    "or", //14
    "and", //15
    "not",    //   16
    "ass"    // присваивание  17
};
//4 таблица

string D[] = {
    "{",//1
    "}", //2
    ":",//3
    ";", //4
    ",", //5
    "(", //6
    ")",//7
    //  разделители

    "+",//8
    "-", //9
    "*", //10
    "/",   //11
    // знаки операций

    "<", //12
    ">", //13
    "=",//14
    "<=", //15
    ">=",//16
    "<>",  //17
    // отношения

    "%",//18 целый
    "!",//19 действительный
    "$"    //20      логический 
    //типы данных
};


vector<string> I; //переменные, таблица 3
vector<string> N; //числа, таблица 2


ifstream file;
char cur;
string S;



void gc() {
    file.get(cur);
    if (file.eof()) cur = '\0';
}

bool let() { return (cur >= 'a' && cur <= 'z') || (cur >= 'A' && cur <= 'Z'); }
bool dig() { return (cur >= '0' && cur <= '9'); }

int look(string table[], int size, string s) {
    for (int i = 0; i < size; i++) {
        if (table[i] == s) return i + 1;
    }
    return 0;
}



void scan() {
    cout << setw(15) << left << "лексема" << "  " << "таблица, номер" << endl;
   

    while (cur != '\0') {
        
        if (isspace(cur)) { gc(); continue; }

        
        if (cur == '{') {
            while (cur != '}' && cur != '\0') gc();
            gc(); continue;
        }

       
        if (let()) {
            S = "";
            while (let() || dig()) { S += cur; gc(); }

            
            int j = look(R, 17, S);
            if (j) {
                cout << setw(15) << left << S << "  (1, " << j << ")" << endl;
            }
            else {
                
                int k = 0;
                for (int i = 0; i < I.size(); i++) if (I[i] == S) k = i + 1;
                if (!k) { I.push_back(S); k = I.size(); }
                cout << setw(15) << left << S << "  (3, " << k << ")" << endl;
            }
        }

       
        else if (dig()) {
            S = "";
            while (dig() || cur == '.') { S += cur; gc(); }
           
            N.push_back(S);
            cout << setw(15) << left << S << "  (2, " << N.size() << ")" << endl;
        }

        
        else {
            S = ""; S += cur;
            char next;
            file.get(next);
            string double_op = S; double_op += next;

           
            int j2 = look(D, 20, double_op);
            if (j2) {
                cout << setw(15) << left << double_op << "  (4, " << j2 << ")" << endl;
                gc();
            }
            else {
                file.putback(next);
                int j1 = look(D, 20, S);
                if (j1) {
                    cout << setw(15) << left << S << "  (4, " << j1 << ")" << endl;
                }
                else if (S[0] != '\0') {
                    cout << "Error: [" << S << "]" << endl;
                }
                gc();
            }
        }
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    file.open("test.txt");
    if (!file.is_open()) {
        cout << "Error" << endl;
        return 1;
    }
    gc();    
    scan();  
    file.close();
    return 0;
}
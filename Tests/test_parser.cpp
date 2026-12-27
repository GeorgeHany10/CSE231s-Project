#include "matrix.h"

// gives true if s is a true number like 5, -2.5 or +3
bool isNumber(string s) {
    int digits = 0;
    int dots = 0;

    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] >= '0' && s[i] <= '9') {
            digits++;
        } else if (s[i] == '.') {
            dots++;
        } else if (i == 0 && (s[i] == '+' || s[i] == '-')) {
            // the sign is only at the start
        } else {
            return false;
        }
    }
    return digits > 0 && dots <= 1;
}

// change string like 5, 4i or 3-2i into a Complex 
Complex parseNumber(string s) {
    int length = s.length();

    // case 1: there is no i, so it is a real number
    if (s[length - 1] != 'i') {
        if (!isNumber(s)) {
            error();
        }
        return Complex(atof(s.c_str()), 0);
    }

    // case 2: it ends with i, so it is imaginary or complex so removing the i
    s = s.substr(0, length - 1);

    // find the + or - that is at the start of the imaginary part
    int split = 0;
    for (int i = 1; i < (int)s.length(); i++) {
        if (s[i] == '+' || s[i] == '-') {
            split = i;
        }
    }

    string realText = s.substr(0, split);
    string imagText = s.substr(split);

    // turn i into 1i, and turn -i into -1i
    if (imagText == "" || imagText == "+") {
        imagText = "1";
    }
    if (imagText == "-") {
        imagText = "-1";
    }

    if (!isNumber(imagText)) {
        error();
    }
    if (realText != "" && !isNumber(realText)) {
        error();
    }
    return Complex(atof(realText.c_str()), atof(imagText.c_str()));
}

Matrix parseMatrix(string s){
    Matrix m;
    int n=s.size();
    if(n<2 || s[0] !='[' || s[n-1] !=']'){
        error();
    }
    int row=0 , col=0;
    string token="";
    for(int i=1; i<n; i++){
        char c=s[i];
        if(i==n-1) c=';';          // treat the last ] as ; to end the last number and  row

        if(c!=' ' && c!=';'){
            token+= c;
            continue;
        }

        if(token!=""){             // skip extra spaces
            if(row>=100 || col>=100) error();
            m.setValue(row, col, parseNumber(token));
            col++;
            token="";
        }

        if(c==';'){
            if(col==0) error();                  // error for indicating empty row
            if(row==0) m.setCols(col);
            else if(col!=m.getCols()) error();   // row has number of cols different from that of first row 
            row++;
            col=0;
        }
    }
    m.setRows(row);
    return m;
}

string matrixToString(const Matrix& m){
    ostringstream out;
    out <<"[";
    for(int i=0 ; i<m.getRows(); i++){
        if(i>0) out<<";";
        for(int j=0; j<m.getCols();j++){
            if(j>0) out<< " ";
            out<< m.getValue(i ,j).toString();
        }
    }
    out<<"]";
    return out.str();
}

void printMatrix(const Matrix& m){
    cout << matrixToString(m);
}


void test(string input, string expected){
    cout<<"Expected: " << expected << endl;
    Matrix m = parseMatrix(input);
    cout<< "Actual: ";
    printMatrix(m);
    cout << endl;
    if(matrixToString(m) == expected) cout<<"PASS" << endl;
    else cout << "FAIL" << endl;
}

int main (){
    test("[1 -2.5;4 5.2]", "[1 -2.5;4 5.2]");       // test for normal numbers accepted
    test("[-3 2+4i;-i 6-1.5i]", "[-3 2+4i;-1i 6-1.5i]");  // test for negative and complex accepted
    
    // ERROR as cols are not equal. put it last as ERROR closes the program
    parseMatrix("[1 2;3]");
    return 0;
}

#include <iostream>
#include <string>
#include <sstream>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <complex>
using namespace std;

// ============ Part 1: Complex and Matrix classes ============
// اطبع ايرور و اقفل البروجرام كله
void error()
{
    cout << "ERROR";
    exit(0);
}

// change a float to a string
string floatToString(float x)
{
    x = round(x * 10000) / 10000; // كدا اربعة بعد البوينت بس
    if (x == 0)
    {
        x = 0; //  -0عشان امنع الايرور بتاعة
    }
    ostringstream ss;
    if (fabs(x) >= 1000000) {      // big numbers: do not print like 1e+06
        ss.setf(ios::fixed);
        ss.precision(0);
    }
    ss << x;
    return ss.str();
}

class Complex
{
private:
    float real;
    float imag;

public:
    Complex()
    {
        real = 0;
        imag = 0;
    }

    Complex(float r, float i)
    {
        real = r;
        imag = i;
    }

    float getReal() const
    {
        return real;
    }

    float getImag() const
    {
        return imag;
    }

    void setReal(float r)
    {
        real = r;
    }

    void setImag(float i)
    {
        imag = i;
    }

    Complex operator+(const Complex &other) const
    {
        float r = real + other.real;
        float i = imag + other.imag;
        return Complex(r, i);
    }

    Complex operator-(const Complex &other) const
    {
        float r = real - other.real;
        float i = imag - other.imag;
        return Complex(r, i);
    }

    Complex operator*(const Complex &other) const
    {
        float r = real * other.real - imag * other.imag;
        float i = real * other.imag + imag * other.real;
        return Complex(r, i);
    }

    Complex operator/(const Complex &other) const
    {
        float bottom = other.real * other.real + other.imag * other.imag;
        if (bottom == 0)
        {
            error();
        }
        float r = (real * other.real + imag * other.imag) / bottom;
        float i = (imag * other.real - real * other.imag) / bottom;
        return Complex(r, i);
    }

    string toString() const
    {
        string r = floatToString(real);
        string i = floatToString(imag);

        if (i == "0")
        {
            return r; // example: 5
        }
        if (r == "0")
        {
            return i + "i"; // example: 2i
        }
        if (i[0] == '-')
        {
            return r + i + "i"; // example: 3-4i
        }
        return r + "+" + i + "i"; // example: 3+4i
    }
};

class Matrix
{
private:
    Complex data[100][100];
    int rows;
    int cols;

public:
    Matrix()
    {
        rows = 0;
        cols = 0;
    }

    Matrix(int r, int c)
    {
        rows = r;
        cols = c;
    }

    int getRows() const
    {
        return rows;
    }

    int getCols() const
    {
        return cols;
    }

    void setRows(int r)
    {
        rows = r;
    }

    void setCols(int c)
    {
        cols = c;
    }

    Complex getValue(int i, int j) const
    {
        return data[i][j];
    }

    void setValue(int i, int j, const Complex &value)
    {
        data[i][j] = value;
    }
};

// ============ Part 2: Parser and Printing ============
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



// ============ Test of Part 1 ============
namespace part1_test {

void check(const Complex &result, string expected)
{
    cout << result.toString() << " ";
    if (result.toString() == expected)
    {
        cout << "PASS" << endl;
    }
    else
    {
        cout << "FAIL" << endl;
    }
}

int main()
{
    Complex a(5, 1);
    Complex b(2, -3);

    check(a + b, "7-2i");
    check(a - b, "3+4i");
    check(a * b, "13-13i");
    check(a / b, "0.5385+1.3077i");

    //  بتيست الماتركس و بحط نامبر فيها و باخده لما بيتقرى
    Matrix m(2, 3);
    m.setValue(1, 2, a);
    check(m.getValue(1, 2), "5+1i");
    return 0;
}

} // namespace part1_test

// ============ Test of Part 2 ============
namespace part2_test {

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

} // namespace part2_test

// ============ Add, Subtract, Transpose ============
namespace ops_part {

typedef complex<float> Complex;
typedef vector<vector<Complex> > Matrix;

void error() {
    cout << "ERROR" << endl;
    exit(0);
}

// true if A and B have the same rows and columns
bool sameSize(Matrix A, Matrix B) {
    if (A.size() == B.size() && A[0].size() == B[0].size()) {
        return true;
    }
    return false;
}

// true if rows = columns
bool isSquare(Matrix A) {
    if (A.size() == A[0].size()) {
        return true;
    }
    return false;
}

Matrix add(Matrix A, Matrix B) {
    if (!sameSize(A, B)) {
        error();
    }
    for (int i = 0; i < (int)A.size(); i++) {
        for (int j = 0; j < (int)A[0].size(); j++) {
            A[i][j] = A[i][j] + B[i][j];
        }
    }
    return A;
}

Matrix subtract(Matrix A, Matrix B) {
    if (!sameSize(A, B)) {
        error();
    }
    for (int i = 0; i < (int)A.size(); i++) {
        for (int j = 0; j < (int)A[0].size(); j++) {
            A[i][j] = A[i][j] - B[i][j];
        }
    }
    return A;
}

// rows become columns
Matrix transpose(Matrix A) {
    Matrix T(A[0].size(), vector<Complex>(A.size()));
    for (int i = 0; i < (int)A.size(); i++) {
        for (int j = 0; j < (int)A[0].size(); j++) {
            T[j][i] = A[i][j];
        }
    }
    return T;
}


void printMatrix(Matrix A) {
    for (int i = 0; i < (int)A.size(); i++) {
        for (int j = 0; j < (int)A[0].size(); j++) {
            cout << A[i][j] << " ";
        }
        cout << endl;
    }
}

int main() {
    Matrix A = {{1, 2}, {3, 4}};
    Matrix B = {{5, 6}, {7, 8}};
    Matrix C = {{1, 2, 3}, {4, 5, 6}};

    cout << "Add:" << endl;
    printMatrix(add(A, B));

    cout << "Subtract:" << endl;
    printMatrix(subtract(A, B));

    cout << "Transpose:" << endl;
    printMatrix(transpose(C));

    cout << "isSquare(C): " << isSquare(C) << endl;

    cout << "Different sizes:" << endl;
    printMatrix(add(A, C));   // prints ERROR

    return 0;
}

} // namespace ops_part

// ============ Multiply and Power ============
namespace mulpow_part {

const int MAX = 100;

void printMatrix(float r[MAX][MAX], float im[MAX][MAX], int rows, int cols) {
    cout << "[";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << r[i][j];
            if (im[i][j] > 0) cout << "+" << im[i][j] << "i";
            else if (im[i][j] < 0) cout << im[i][j] << "i";
            if (j < cols - 1) cout << " ";
        }
        if (i < rows - 1) cout << ";";
    }
    cout << "]" << endl;
}

bool multiply(float A_r[MAX][MAX], float A_i[MAX][MAX], int rA, int cA,
              float B_r[MAX][MAX], float B_i[MAX][MAX], int rB, int cB,
              float res_r[MAX][MAX], float res_i[MAX][MAX], int &rRes, int &cRes) {
    if (cA != rB) return false;
    rRes = rA; cRes = cB;
    for (int i = 0; i < rA; i++) {
        for (int j = 0; j < cB; j++) {
            res_r[i][j] = 0; res_i[i][j] = 0;
            for (int k = 0; k < cA; k++) {
                res_r[i][j] += A_r[i][k] * B_r[k][j] - A_i[i][k] * B_i[k][j];
                res_i[i][j] += A_r[i][k] * B_i[k][j] + A_i[i][k] * B_r[k][j];
            }
        }
    }
    return true;
}

bool power(float A_r[MAX][MAX], float A_i[MAX][MAX], int r, int c,
           float x, float res_r[MAX][MAX], float res_i[MAX][MAX]) {
    if (r != c || x <= 0 || floor(x) != x) return false;
    int exp = (int)x, rt, ct;
    float tmp_r[MAX][MAX], tmp_i[MAX][MAX];

    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++) { res_r[i][j] = A_r[i][j]; res_i[i][j] = A_i[i][j]; }

    for (int step = 1; step < exp; step++) {
        multiply(res_r, res_i, r, c, A_r, A_i, r, c, tmp_r, tmp_i, rt, ct);
        for (int i = 0; i < r; i++)
            for (int j = 0; j < c; j++) { res_r[i][j] = tmp_r[i][j]; res_i[i][j] = tmp_i[i][j]; }
    }
    return true;
}

int main() {
    float res_r[MAX][MAX], res_i[MAX][MAX];
    int rRes, cRes;

    // 1. Example 2 Power
    float P_r[MAX][MAX] = {{1, -2.5}, {4, 5.2}}, P_i[MAX][MAX] = {{0, 0}, {0, 0}};
    cout << "Test 1 (Power Ex2): ";
    if (power(P_r, P_i, 2, 2, 2, res_r, res_i)) printMatrix(res_r, res_i, 2, 2); else cout << "ERROR\n";

    // 2. Real Multiply
    float A_r[MAX][MAX] = {{1, 2}, {3, 4}}, A_i[MAX][MAX] = {{0, 0}, {0, 0}};
    float B_r[MAX][MAX] = {{2, 0}, {1, 2}}, B_i[MAX][MAX] = {{0, 0}, {0, 0}};
    cout << "Test 2 (Real Mul): ";
    if (multiply(A_r, A_i, 2, 2, B_r, B_i, 2, 2, res_r, res_i, rRes, cRes)) printMatrix(res_r, res_i, rRes, cRes); else cout << "ERROR\n";

    // 3. Complex Multiply
    float C1_r[MAX][MAX] = {{1, 3}, {0, 1}}, C1_i[MAX][MAX] = {{2, 0}, {0, -1}};
    float C2_r[MAX][MAX] = {{2, 0}, {1, 2}}, C2_i[MAX][MAX] = {{0, 1}, {0, 0}};
    cout << "Test 3 (Complex Mul): ";
    if (multiply(C1_r, C1_i, 2, 2, C2_r, C2_i, 2, 2, res_r, res_i, rRes, cRes)) printMatrix(res_r, res_i, rRes, cRes); else cout << "ERROR\n";

    // 4-7. ERROR cases
    cout << "Test 4 (Size Err): " << (multiply(A_r, A_i, 2, 2, B_r, B_i, 3, 2, res_r, res_i, rRes, cRes) ? "OK\n" : "ERROR\n");
    cout << "Test 5 (Non-sq Err): " << (power(P_r, P_i, 2, 3, 2, res_r, res_i) ? "OK\n" : "ERROR\n");
    cout << "Test 6 (Neg Pow Err): " << (power(P_r, P_i, 2, 2, -2, res_r, res_i) ? "OK\n" : "ERROR\n");
    cout << "Test 7 (Frac Pow Err): " << (power(P_r, P_i, 2, 2, 2.5, res_r, res_i) ? "OK\n" : "ERROR\n");

    return 0;
}

} // namespace mulpow_part

// ============ Determinant (real numbers) ============
namespace det_part {

float determinant(float A[100][100], int n) {
	float copy[100][100]; 
	float det = 1.0;
	for (int i = 0; i < n; i++) //for rows
	{
		for (int j = 0; j < n; j++) //for columns
		{
			copy[i][j] = A[i][j];
		}
	}
	for (int i = 0; i < n; i++) {
		if (fabs(copy[i][i]) < 1e-9) //if copy[i][i] equal 0 check another element at the same column
		{
			int swaprow = -1;
			for (int r = i + 1; r < n; r++) {
				if (fabs(copy[r][i]) > 1e-9) {
					swaprow = r;
					break;
				}
			}
			if (swaprow == -1) return 0; //if the whole column's elemente equal zeros so the determinant equals 0
			for (int c = 0; c < n; c++) {

				swap(copy[i][c], copy[swaprow][c]); //swap the rows
			}
			det *= -1; //mathematically we flip the sign of determinant when we swap rows
		}
				det = det * copy[i][i];
				for (int j = i + 1; j < n; j++) {
					float factor = copy[j][i] / copy[i][i]; 
					for (int k = i; k < n; k++) {
						copy[j][k] -= factor * copy[i][k]; //to make the elemnets below = 0
					}
				}
			}
		return det;
}
        


			int main() {
	float testMatrix[100][100] = {
		{ 1, -2.5 },
		{ 4,  5.2 }
	};

	cout << "Determinant = " << determinant(testMatrix, 2) << endl;
	return 0;
}

} // namespace det_part

// ============ Inverse and Divide ============
namespace inv_part {

// TEMPORARY multiply: remove it and use our teammate's function
vector<vector<complex<float>>> multiply(vector<vector<complex<float>>> A,
                                        vector<vector<complex<float>>> B)
{
    int rowsA = A.size();
    int colsA = A[0].size();
    int rowsB = B.size();
    int colsB = B[0].size();

    if (colsA != rowsB)
    {
        throw 1;
    }

    vector<vector<complex<float>>> C(rowsA, vector<complex<float>>(colsB));

    for (int i = 0; i < rowsA; i++)
    {
        for (int j = 0; j < colsB; j++)
        {
            complex<float> sum = 0;
            for (int k = 0; k < colsA; k++)
            {
                sum = sum + A[i][k] * B[k][j];
            }
            C[i][j] = sum;
        }
    }

    return C;
}

vector<vector<complex<float>>> inverse(vector<vector<complex<float>>> A)
{
    int n = A.size();

    // step 1: check that the matrix is square
    for (int i = 0; i < n; i++)
    {
        int columns = A[i].size();
        if (columns != n)
        {
            throw 1;
        }
    }

    // step 2: make the identity matrix
    vector<vector<complex<float>>> I(n, vector<complex<float>>(n));
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (i == j)
            {
                I[i][j] = 1;
            }
            else
            {
                I[i][j] = 0;
            }
        }
    }

    // step 3: find the biggest value, to know what "almost zero" means
    float biggest = 0;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (abs(A[i][j]) > biggest)
            {
                biggest = abs(A[i][j]);
            }
        }
    }
    float smallNumber = biggest * n * 0.0000001192f;

    // step 4: Gauss-Jordan, one column at a time
    for (int col = 0; col < n; col++)
    {
        // find the row with the biggest value in this column
        int pivotRow = col;
        for (int row = col + 1; row < n; row++)
        {
            if (abs(A[row][col]) > abs(A[pivotRow][col]))
            {
                pivotRow = row;
            }
        }

        // if it is almost zero, there is no inverse
        if (abs(A[pivotRow][col]) <= smallNumber)
        {
            throw 1;
        }

        // swap the two rows in both matrices
        for (int j = 0; j < n; j++)
        {
            complex<float> temp = A[col][j];
            A[col][j] = A[pivotRow][j];
            A[pivotRow][j] = temp;

            complex<float> temp2 = I[col][j];
            I[col][j] = I[pivotRow][j];
            I[pivotRow][j] = temp2;
        }

        // divide the pivot row so the pivot becomes 1
        complex<float> pivot = A[col][col];
        for (int j = 0; j < n; j++)
        {
            A[col][j] = A[col][j] / pivot;
            I[col][j] = I[col][j] / pivot;
        }

        // make all the other values in this column equal to 0
        for (int row = 0; row < n; row++)
        {
            if (row != col)
            {
                complex<float> factor = A[row][col];
                for (int j = 0; j < n; j++)
                {
                    A[row][j] = A[row][j] - factor * A[col][j];
                    I[row][j] = I[row][j] - factor * I[col][j];
                }
            }
        }
    }

    return I;
}

vector<vector<complex<float>>> divide(vector<vector<complex<float>>> A,
                                      vector<vector<complex<float>>> B)
{
    vector<vector<complex<float>>> B_inv = inverse(B);
    vector<vector<complex<float>>> result = multiply(A, B_inv);
    return result;
}

// ---------- testing ----------
void printMatrix(vector<vector<complex<float>>> M)
{
    int rows = M.size();
    int cols = M[0].size();

    cout << "[";
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            float realPart = M[i][j].real() + 0.0f;  // +0 turns -0 into 0
            float imagPart = M[i][j].imag() + 0.0f;

            cout << realPart;
            if (imagPart > 0)
            {
                cout << "+" << imagPart << "i";
            }
            if (imagPart < 0)
            {
                cout << imagPart << "i";
            }

            if (j < cols - 1)
            {
                cout << " ";
            }
        }
        if (i < rows - 1)
        {
            cout << ";";
        }
    }
    cout << "]" << endl;
}

int main()
{
    // test 1: normal inverse
    vector<vector<complex<float>>> A = {{4, 7}, {2, 6}};
    printMatrix(inverse(A));

    // test 2: needs a row swap
    vector<vector<complex<float>>> B = {{0, 1}, {1, 0}};
    printMatrix(inverse(B));

    // test 3: complex numbers
    vector<vector<complex<float>>> C = {{complex<float>(0, 1), 0}, {0, 2}};
    printMatrix(inverse(C));

    // test 4: division
    vector<vector<complex<float>>> D = {{1, 2}, {3, 4}};
    printMatrix(divide(D, A));

    // test 5: determinant is zero
    vector<vector<complex<float>>> E = {{1, 2}, {2, 4}};
    try
    {
        printMatrix(inverse(E));
    }
    catch (int error)
    {
        cout << "ERROR" << endl;
    }

    return 0;
}

} // namespace inv_part

// ============ Joining the parts together ============

// Matrix -> the vector type used by add, subtract and transpose
ops_part::Matrix toVector(const Matrix& m) {
    ops_part::Matrix v(m.getRows(), vector<complex<float> >(m.getCols()));
    for (int i = 0; i < m.getRows(); i++) {
        for (int j = 0; j < m.getCols(); j++) {
            Complex x = m.getValue(i, j);
            v[i][j] = complex<float>(x.getReal(), x.getImag());
        }
    }
    return v;
}

// vector type -> Matrix, then print it in the project format
void printVector(const ops_part::Matrix& v) {
    static Matrix m;    // static: a Matrix is big, so keep it off the stack
    m.setRows(v.size());
    m.setCols(v[0].size());
    for (int i = 0; i < m.getRows(); i++) {
        for (int j = 0; j < m.getCols(); j++) {
            m.setValue(i, j, Complex(v[i][j].real(), v[i][j].imag()));
        }
    }
    printMatrix(m);
    cout << endl;
}

// Matrix -> two float arrays (real and imaginary) used by multiply and power
void toArrays(const Matrix& m, float re[100][100], float im[100][100]) {
    for (int i = 0; i < m.getRows(); i++) {
        for (int j = 0; j < m.getCols(); j++) {
            re[i][j] = m.getValue(i, j).getReal();
            im[i][j] = m.getValue(i, j).getImag();
        }
    }
}

void printArrays(float re[100][100], float im[100][100], int rows, int cols) {
    static Matrix m;
    m.setRows(rows);
    m.setCols(cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            m.setValue(i, j, Complex(re[i][j], im[i][j]));
        }
    }
    printMatrix(m);
    cout << endl;
}

// same steps as det_part::determinant, but for complex numbers
Complex determinantComplex(const Matrix& m) {
    static Matrix copy;
    copy = m;
    int n = copy.getRows();
    Complex det(1, 0);
    for (int i = 0; i < n; i++) {
        // find a row whose element in this column is not zero
        int pivot = -1;
        for (int r = i; r < n; r++) {
            Complex x = copy.getValue(r, i);
            if (fabs(x.getReal()) > 1e-9 || fabs(x.getImag()) > 1e-9) {
                pivot = r;
                break;
            }
        }
        if (pivot == -1) {
            return Complex(0, 0);
        }
        if (pivot != i) {
            for (int c = 0; c < n; c++) {
                Complex temp = copy.getValue(i, c);
                copy.setValue(i, c, copy.getValue(pivot, c));
                copy.setValue(pivot, c, temp);
            }
            det = det * Complex(-1, 0);
        }
        det = det * copy.getValue(i, i);
        for (int j = i + 1; j < n; j++) {
            Complex factor = copy.getValue(j, i) / copy.getValue(i, i);
            for (int k = i; k < n; k++) {
                copy.setValue(j, k, copy.getValue(j, k) - factor * copy.getValue(i, k));
            }
        }
    }
    return det;
}

// remove spaces at the start and the end of an input line
string readLine() {
    string s;
    getline(cin, s);
    while (s != "" && (s[s.length() - 1] == ' ' || s[s.length() - 1] == '\r' || s[s.length() - 1] == '\t')) {
        s.erase(s.length() - 1);
    }
    while (s != "" && (s[0] == ' ' || s[0] == '\t')) {
        s.erase(0, 1);
    }
    return s;
}

// ============ The program ============
int main() {
    static Matrix A;
    static Matrix B;
    static float Ar[100][100], Ai[100][100];
    static float Br[100][100], Bi[100][100];
    static float Rr[100][100], Ri[100][100];

    A = parseMatrix(readLine());
    string op = readLine();

    if (op == "+" || op == "-") {
        B = parseMatrix(readLine());
        if (op == "+") {
            printVector(ops_part::add(toVector(A), toVector(B)));
        } else {
            printVector(ops_part::subtract(toVector(A), toVector(B)));
        }
    } else if (op == "*") {
        B = parseMatrix(readLine());
        toArrays(A, Ar, Ai);
        toArrays(B, Br, Bi);
        int rows, cols;
        if (!mulpow_part::multiply(Ar, Ai, A.getRows(), A.getCols(),
                                   Br, Bi, B.getRows(), B.getCols(),
                                   Rr, Ri, rows, cols)) {
            error();
        }
        printArrays(Rr, Ri, rows, cols);
    } else if (op == "^") {
        string x = readLine();
        if (!isNumber(x)) {
            error();
        }
        toArrays(A, Ar, Ai);
        if (!mulpow_part::power(Ar, Ai, A.getRows(), A.getCols(),
                                atof(x.c_str()), Rr, Ri)) {
            error();
        }
        printArrays(Rr, Ri, A.getRows(), A.getCols());
    } else if (op == "T") {
        printVector(ops_part::transpose(toVector(A)));
    } else if (op == "D") {
        if (!ops_part::isSquare(toVector(A))) {
            error();
        }
        bool hasImaginary = false;
        toArrays(A, Ar, Ai);
        for (int i = 0; i < A.getRows(); i++) {
            for (int j = 0; j < A.getCols(); j++) {
                if (Ai[i][j] != 0) {
                    hasImaginary = true;
                }
            }
        }
        if (hasImaginary) {
            cout << determinantComplex(A).toString() << endl;
        } else {
            float det = det_part::determinant(Ar, A.getRows());
            cout << floatToString(det) << endl;
        }
    } else if (op == "I") {
        // the inverse code uses "throw" when there is no inverse
        try {
            printVector(inv_part::inverse(toVector(A)));
        } catch (int) {
            error();
        }
    } else if (op == "/") {
        B = parseMatrix(readLine());
        try {
            printVector(inv_part::divide(toVector(A), toVector(B)));
        } catch (int) {
            error();
        }
    } else {
        error();
    }
    return 0;
}

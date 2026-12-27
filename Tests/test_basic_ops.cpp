#include <iostream>
#include <vector>
#include <complex>
#include <cstdlib>

using namespace std;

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

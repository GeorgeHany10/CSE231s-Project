#include <iostream>
#include <cmath>
using namespace std;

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
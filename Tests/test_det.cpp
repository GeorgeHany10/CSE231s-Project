#include <iostream>
#include <cmath>

using namespace std;

float determinant(float A[100][100], int n) {
    float copy[100][100];
    float det = 1.0;
    for (int i = 0; i < n; i++) // for rows
    {
        for (int j = 0; j < n; j++) // for columns
        {
            copy[i][j] = A[i][j];
        }
    }
    for (int i = 0; i < n; i++) {
        if (fabs(copy[i][i]) < 1e-9) // if copy[i][i] equal 0 check another element at the same column
        {
            int swaprow = -1;
            for (int r = i + 1; r < n; r++) {
                if (fabs(copy[r][i]) > 1e-9) {
                    swaprow = r;
                    break;
                }
            }
            if (swaprow == -1) return 0; // if the whole column's elements equal zeros so the determinant equals 0
            for (int c = 0; c < n; c++) {
                swap(copy[i][c], copy[swaprow][c]); // swap the rows
            }
            det *= -1; // mathematically we flip the sign of determinant when we swap rows
        }
        det = det * copy[i][i];
        for (int j = i + 1; j < n; j++) {
            float factor = copy[j][i] / copy[i][i];
            for (int k = i; k < n; k++) {
                copy[j][k] -= factor * copy[i][k]; // to make the elements below = 0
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

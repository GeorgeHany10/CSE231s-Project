#include <iostream>
#include <vector>
#include <complex>
#include <cmath>

using namespace std;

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

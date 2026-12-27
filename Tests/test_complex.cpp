#include <iostream>
#include <string>
#include <sstream>
#include <cstdlib>
#include <cmath>
using namespace std;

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

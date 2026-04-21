
#pragma once

class Vector3D {
    //
};

// ------------------------------------------- //

class Matrix
{
public:
    // --- Constructors ---
    Matrix();
    Matrix(int m, int _n);

    //  --- Functions --- 
    void read();
    void print();
    Matrix multiplyExample(Matrix other);
    Matrix multiply(Matrix other);
    Matrix transpose();
    double determinant();
    Matrix inverse();
    Vector3D multiply(Vector3D v);

    //  --- Constants --- 
    static const int M = 10;
    static const int N = 10;

    //  --- Veriables --- 
    double A[M][N];
    int m; // actual number of rows
    int n; // actual number of columns
};


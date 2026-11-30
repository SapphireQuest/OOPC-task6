#pragma once
#include <iostream>

class Matrix
{
    class Data_Block;
    class Proxy;
    
    Data_Block* block;
    static bool isSizeValid(int rows, int columns); 
    bool isIndexValid(int rowidx, int columnidx) const;
    bool isSizeDifferent(const Matrix& m) const;
    void release();
    void detach();

    public:
        Matrix(int rows, int columns, double value = 0);
        Matrix(const Matrix& m);
        ~Matrix();
        double read(int row, int column) const;
        void write(int row, int column, double value);
        Matrix& operator=(const Matrix& m);
        double operator()(int row, int column) const;
        Proxy operator()(int row, int column);
        bool operator==(const Matrix& m) const;
        bool operator!=(const Matrix& m) const;
        Matrix& operator+=(const Matrix& m);
        Matrix& operator-=(const Matrix& m);
        Matrix operator+(const Matrix& m) const;
        Matrix operator-(const Matrix& m) const;
        Matrix operator*(const Matrix& m) const;
        Matrix& operator*=(const Matrix& m);
        friend std::ostream& operator<<(std::ostream& os, const Matrix& m);
        friend std::istream& operator>>(std::istream& is, Matrix& m); 
};

class Matrix::Data_Block
{
    public:
        double **data;
        int rows;
        int columns;
        int refcount;

        Data_Block(int rows, int columns, double value);
        ~Data_Block();
    private:
        Data_Block(const Data_Block& d);
        Data_Block& operator=(const Data_Block& d);
};

class Matrix::Proxy
{
    friend class Matrix;

    Matrix& m;

    int row, column;
    Proxy(Matrix& m, int row, int column);

    public:
        operator double() const;
        Proxy& operator=(double value);
        Proxy& operator=(const Proxy& other);
};
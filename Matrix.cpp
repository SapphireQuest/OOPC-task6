#include "Matrix.h"
#include "MatrixExceptions.h" 
#include <iostream>

Matrix::Data_Block::Data_Block(int rows, int columns, double value)
{
    refcount = 1;
    this->rows = rows;
    this->columns = columns;
    data = new double*[rows];
    data[0] = new double[rows*columns];

    for(int i = 1; i < rows; i++)
    {
        data[i] = data[i-1] + columns;
    }

    for(int i = 0; i < rows*columns; i++)
    {
        data[0][i] = value;
    }
}       

Matrix::Data_Block::~Data_Block()
{
    delete[] data[0];
    delete[] data;
}

Matrix::Matrix(int rows, int columns, double value)
{
    if(!isSizeValid(rows, columns))
    {
        throw InvalidSizeException();
    }
    block = new Data_Block(rows, columns, value);
}

Matrix::~Matrix()
{
    this->release(); 
}

Matrix::Matrix(const Matrix& m)
{
    m.block->refcount++;
    this->block = m.block;
}


bool Matrix::isSizeValid(int rows, int columns) 
{
    return rows > 0 && columns > 0;
}

bool Matrix::isIndexValid(int rowidx, int columnidx) const
{
    int numOfRows = this->block->rows;
    int numOfCols = this->block->columns;
    if(rowidx >= numOfRows || columnidx >= numOfCols || rowidx < 0 || columnidx < 0)
    {
        return false;
    }
    return true;
}


Matrix& Matrix::operator=(const Matrix& m)
{
    m.block->refcount++;
    this->release();
    this->block = m.block;
    return *this;
}

void Matrix::release()
{
    block->refcount--;
    if(block->refcount == 0)
    {
        delete block;
    }
}


std::ostream& operator<<(std::ostream& os, const Matrix& m)
{
    int rows = m.block->rows;
    int cols = m.block->columns;
    os << rows << " " << cols;
    os << "\n";
    for(int r = 0; r < rows; r++)
    {
        for(int c = 0; c < cols;c++)
        {
            os << m.block->data[r][c];
            os << " ";
        }
        os << "\n";
    }
    return os;
}

std::istream& operator>>(std::istream& is, Matrix& m)
{
    int numOfRows, numOfCols;
    double value;
    if (!(is >> numOfRows >> numOfCols))
    {
        throw ReadErrorException();
    }
    if(!Matrix::isSizeValid(numOfRows, numOfCols))
    {
        throw InvalidSizeException();
    }
    Matrix tmp(numOfRows, numOfCols);
    for(int r = 0; r < numOfRows; r++)
    {
        for(int c = 0; c < numOfCols; c++)
        {
            if (!(is >> value))
            {
                throw ReadErrorException();
            }
            tmp.block->data[r][c] = value;
        }
    }
    m = tmp;
    return is;
}


Matrix::Proxy::Proxy(Matrix& m, int row, int column) : m(m), row(row), column(column){}

Matrix::Proxy Matrix::operator()(int row, int column)
{
    return Proxy(*this, row, column);
}

Matrix::Proxy::operator double() const
{
   return m.read(row, column);
}

double Matrix::read(int row, int column) const
{
    if(!isIndexValid(row,column))
    {
        throw InvalidIndexException();
    }
    return this->block->data[row][column];
}

Matrix::Proxy& Matrix::Proxy::operator=(double value)
{
    this->m.write(row, column, value);
    return *this;
}

void Matrix::write(int row, int column, double value)
{
    if(!isIndexValid(row,column))
    {
        throw InvalidIndexException();
    }
    this->detach(); 
    this->block->data[row][column] = value;
}

void Matrix::detach()
{
    if(this->block->refcount > 1)
    {
        int numOfRows = this->block->rows;
        int numOfCols = this->block->columns;
        Matrix::Data_Block* newBlock = new Data_Block(numOfRows, numOfCols, 0);
        for(int i = 0; i < numOfRows*numOfCols; i++)
        {
            newBlock->data[0][i] = this->block->data[0][i];
        }
        this->block->refcount--;
        this->block = newBlock;
    }
}

Matrix::Proxy& Matrix::Proxy::operator=(const Proxy& other)
{
    double value = other.m.read(other.row, other.column);
    this->m.write(row, column, value);
    return *this;
}

double Matrix::operator()(int row, int column) const
{
    return this->read(row, column);
}

bool Matrix::operator==(const Matrix& m) const
{
    if(this->block == m.block)
    {
        return true;
    }
    if(isSizeDifferent(m))
    {
        return false;
    }
    for(int r = 0; r < this->block->rows; r++)
    {
        for(int c = 0; c < this->block->columns; c++)
        {
            if(this->block->data[r][c] != m.block->data[r][c])
            {
                return false;
            }
        }
    }
    return true;
}

bool Matrix::operator!=(const Matrix& m) const
{
    return !(*this == m);
}

Matrix& Matrix::operator+=(const Matrix& m)
{
    if(isSizeDifferent(m))
    {
        throw DimensionMismatchException();
    }
    this->detach();
    for(int r = 0; r < this->block->rows; r++)
    {
        for(int c = 0; c < this->block->columns; c++)
        {
            this->block->data[r][c] += m.block->data[r][c];
        }
    }
    return *this;
}

bool Matrix::isSizeDifferent(const Matrix& m) const
{
    return this->block->rows != m.block->rows || this->block->columns != m.block->columns;
}

Matrix& Matrix::operator-=(const Matrix& m)
{
    if(isSizeDifferent(m))
    {
        throw DimensionMismatchException();
    }
    this->detach();
    for(int r = 0; r < this->block->rows; r++)
    {
        for(int c = 0; c < this->block->columns; c++)
        {
            this->block->data[r][c] -= m.block->data[r][c];
        }
    }
    return *this;
}

Matrix Matrix::operator+(const Matrix& m) const
{
    Matrix res = *this;
    res += m;
    return res;
}

Matrix Matrix::operator-(const Matrix& m) const
{
    Matrix res = *this;
    res -= m;
    return res;
}

Matrix Matrix::operator*(const Matrix& m) const 
{
    int row1 = this->block->rows;
    int column1 = this->block->columns;
    int row2 = m.block->rows;
    int column2 = m.block->columns;
    if(row2 != column1)
    {
        throw DimensionMismatchException();
    }

    Matrix res(row1,column2, 0);

    for(int r = 0; r < row1; r++)
    {
        for(int c = 0; c < column2; c++)
        {
            double multi = 0;
            for(int i = 0; i < column1; i++)
            {
                multi += this->block->data[r][i] * m.block->data[i][c];  
            }
            res.block->data[r][c] = multi;
        }
    }
    return res;
}

Matrix& Matrix::operator*=(const Matrix& m)
{
    *this = *this * m;
    return *this;
}
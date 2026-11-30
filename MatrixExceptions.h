#pragma once
#include <exception>

class MatrixException : public std::exception
{
    public:
        const char* what() const noexcept override { return "Basic exception"; }
};

class InvalidSizeException : public MatrixException
{
    public:
        const char* what() const noexcept override { return "Invalid Size of the Matrix."; }
};

class InvalidIndexException : public MatrixException
{
    public:
        const char* what() const noexcept override { return "Invalid index."; }
};

class DimensionMismatchException : public MatrixException
{
    public:
        const char* what() const noexcept override { return "Invalid dimensions of one of the matrixes."; }
};

class ReadErrorException : public MatrixException
{
    public:
        const char* what() const noexcept override { return "Failed to read contents of the matrix file."; }
};
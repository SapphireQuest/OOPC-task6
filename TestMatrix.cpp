#include "Matrix.h"
#include "MatrixExceptions.h"

#include <iostream>


int main()
{
    Matrix a(5,5,1);
    Matrix b(10,10);
    Matrix c = a;
    a = b;

    std::cout << c << std::endl;
    std::cout << c(0,0) << std::endl;

    Matrix e(2,2,1);
    Matrix d = e;
    d(0,0) = 7;
    std::cout << e(0,0) << " " << d(0,0) << std::endl;

    const Matrix k(2,2,4);
    std::cout << k(1,1) << std::endl;
    // k(1,1) = 5;

    try{
        Matrix z(0,3);
    }
    catch (const MatrixException& ex)
    {
        std::cout << ex.what() << std::endl;
    }

    return 0;
}
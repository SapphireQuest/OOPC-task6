#include "Matrix.h"
#include "MatrixExceptions.h"

#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>

int passed = 0;
int failed = 0;

void check(bool condition, const char* description)
{
    if (condition)
    {
        std::cout << "  [PASS] " << description << std::endl;
        passed++;
    }
    else
    {
        std::cout << "  [FAIL] " << description << std::endl;
        failed++;
    }
}

void testConstructor()
{
    std::cout << "\n--- Constructor ---" << std::endl;

    Matrix m(2, 3);
    check(m(0, 0) == 0 && m(1, 2) == 0, "default value is 0");

    Matrix n(2, 2, 5);
    check(n(0, 0) == 5 && n(1, 1) == 5, "matrix filled with 5");
}

void testElementAccess()
{
    std::cout << "\n--- Element access ---" << std::endl;

    Matrix m(2, 2);
    m(0, 1) = 7;
    check(m(0, 1) == 7, "write and read back one element");
    check(m(0, 0) == 0, "other elements stay 0");

    m(1, 0) = m(0, 1);
    check(m(1, 0) == 7, "m(1, 0) = m(0, 1)");

    m(0, 0) = m(1, 1) = 4;
    check(m(0, 0) == 4 && m(1, 1) == 4, "m(0, 0) = m(1, 1) = 4");

    const Matrix c(2, 2, 3);
    check(c(1, 1) == 3, "read from const matrix");
}

void testCopy()
{
    std::cout << "\n--- Copy constructor ---" << std::endl;

    Matrix a(2, 2, 1);
    Matrix b = a;
    check(a == b, "copy is equal to original");

    b(0, 0) = 9;
    check(a(0, 0) == 1, "original unchanged after writing to copy");
    check(b(0, 0) == 9, "copy has the new value");
}

void testAssignment()
{
    std::cout << "\n--- Assignment ---" << std::endl;

    Matrix a(2, 2, 1);
    Matrix b(3, 3, 2);
    a = b;
    check(a == b, "a = b, different sizes");

    b(0, 0) = 5;
    check(a(0, 0) == 2, "a unchanged after writing to b");

    a = a;
    check(a(2, 2) == 2, "self assignment");

    Matrix c(1, 1);
    c = a = b;
    check(c == b && a == b, "c = a = b");
}

void testReferenceCounting()
{
    std::cout << "\n--- Reference counting ---" << std::endl;

    Matrix a(2, 2, 1);
    Matrix b = a;
    Matrix c = a;

    b(0, 0) = 2;
    check(a(0, 0) == 1 && c(0, 0) == 1, "3 matrices share data, write to b");

    c(1, 1) = 3;
    check(a(1, 1) == 1 && b(1, 1) == 1, "write to c");

    {
        Matrix tmp = a;
        tmp(0, 1) = 4;
    }
    check(a(0, 1) == 1, "a ok after copy goes out of scope");

    Matrix d = a;
    a = Matrix(1, 1);
    check(d(0, 0) == 1 && d(1, 1) == 1, "d ok after a is reassigned");
}

void testComparison()
{
    std::cout << "\n--- Comparison ---" << std::endl;

    Matrix a(2, 3, 1);
    Matrix b(2, 3, 1);
    Matrix c(3, 2, 1);
    check(a == b, "same values are equal");
    check(a != c, "2x3 != 3x2");

    b(1, 2) = 5;
    check(a != b, "one element different");
}

void testAddition()
{
    std::cout << "\n--- Addition ---" << std::endl;

    Matrix a(2, 2, 1);
    Matrix b(2, 2, 2);
    check(a + b == Matrix(2, 2, 3), "1 + 2 = 3");

    a += b;
    check(a == Matrix(2, 2, 3), "a += b");

    Matrix x(2, 2, 1);
    Matrix y(2, 2, 1);
    Matrix z(2, 2, 1);
    x += y += z;
    check(x == Matrix(2, 2, 3) && y == Matrix(2, 2, 2), "x += y += z");
}

void testSubtraction()
{
    std::cout << "\n--- Subtraction ---" << std::endl;

    Matrix a(2, 2, 5);
    Matrix b(2, 2, 2);
    check(a - b == Matrix(2, 2, 3), "5 - 2 = 3");

    a -= b;
    check(a == Matrix(2, 2, 3), "a -= b");
}

void testMultiplication()
{
    std::cout << "\n--- Multiplication ---" << std::endl;

    Matrix a(2, 2);
    a(0, 0) = 1;
    a(0, 1) = 2;
    a(1, 0) = 3;
    a(1, 1) = 4;

    Matrix result = a * a;
    std::cout << result;
    check(result(0, 0) == 7 && result(0, 1) == 10 && result(1, 0) == 15 && result(1, 1) == 22, "a * a");

    Matrix wide = Matrix(2, 3, 1) * Matrix(3, 4, 2);
    check(wide == Matrix(2, 4, 6), "2x3 * 3x4 gives 2x4");

    a *= a;
    check(a == result, "a *= a");
}

void testStreams()
{
    std::cout << "\n--- Streams ---" << std::endl;

    Matrix a(2, 3, 4);
    a(1, 2) = 8;

    std::stringstream ss;
    ss << a;
    Matrix b(1, 1);
    ss >> b;
    check(a == b, "write with << and read back with >>");

    std::ofstream out("test_input.txt");
    out << "2 3\n1 2 3\n4 5 6\n";
    out.close();

    std::ifstream in("test_input.txt");
    Matrix c(1, 1);
    in >> c;
    std::cout << c;
    check(c(0, 0) == 1 && c(1, 2) == 6, "read from file");

    in.close();
    std::remove("test_input.txt");
}

void testInvalidSize()
{
    std::cout << "\n--- Invalid size ---" << std::endl;

    bool thrown = false;
    try
    {
        Matrix m(0, 3);
    }
    catch (const InvalidSizeException& e)
    {
        thrown = true;
    }
    check(thrown, "Matrix(0, 3)");

    thrown = false;
    try
    {
        Matrix m(2, -1);
    }
    catch (const InvalidSizeException& e)
    {
        thrown = true;
    }
    check(thrown, "Matrix(2, -1)");
}

void testInvalidIndex()
{
    std::cout << "\n--- Invalid index ---" << std::endl;

    Matrix m(2, 2, 1);

    bool thrown = false;
    try
    {
        m.read(2, 0);
    }
    catch (const InvalidIndexException& e)
    {
        thrown = true;
    }
    check(thrown, "read (2, 0) from 2x2");

    thrown = false;
    try
    {
        m.read(0, -1);
    }
    catch (const InvalidIndexException& e)
    {
        thrown = true;
    }
    check(thrown, "read (0, -1)");

    thrown = false;
    try
    {
        m(5, 5) = 1;
    }
    catch (const InvalidIndexException& e)
    {
        thrown = true;
    }
    check(thrown, "write to (5, 5)");

    Matrix copy = m;
    try
    {
        copy(9, 9) = 2;
    }
    catch (const InvalidIndexException& e)
    {
    }
    copy(0, 0) = 3;
    check(m(0, 0) == 1, "failed write doesn't break copy-on-write");
}

void testDimensionMismatch()
{
    std::cout << "\n--- Dimension mismatch ---" << std::endl;

    Matrix a(2, 3, 1);
    Matrix b(3, 2, 1);

    bool thrown = false;
    try
    {
        a + b;
    }
    catch (const DimensionMismatchException& e)
    {
        thrown = true;
    }
    check(thrown, "2x3 + 3x2");

    thrown = false;
    try
    {
        a -= b;
    }
    catch (const DimensionMismatchException& e)
    {
        thrown = true;
    }
    check(thrown && a == Matrix(2, 3, 1), "2x3 -= 3x2, a unchanged");

    thrown = false;
    try
    {
        a * a;
    }
    catch (const DimensionMismatchException& e)
    {
        thrown = true;
    }
    check(thrown, "2x3 * 2x3");
}

void testReadErrors()
{
    std::cout << "\n--- Read errors ---" << std::endl;

    Matrix m(1, 1, 9);

    std::istringstream text("abc 1 2");
    bool thrown = false;
    try
    {
        text >> m;
    }
    catch (const ReadErrorException& e)
    {
        thrown = true;
    }
    check(thrown && m(0, 0) == 9, "text instead of size");

    std::istringstream tooShort("2 2 1 2 3");
    thrown = false;
    try
    {
        tooShort >> m;
    }
    catch (const ReadErrorException& e)
    {
        thrown = true;
    }
    check(thrown && m(0, 0) == 9, "only 3 numbers for 2x2");

    std::istringstream zero("0 3");
    thrown = false;
    try
    {
        zero >> m;
    }
    catch (const InvalidSizeException& e)
    {
        thrown = true;
    }
    check(thrown && m(0, 0) == 9, "size 0 3 in input");
}

void testCatchAsBase()
{
    std::cout << "\n--- Catch as base class ---" << std::endl;

    Matrix m(2, 2);

    bool thrown = false;
    try
    {
        m.read(3, 3);
    }
    catch (const MatrixException& e)
    {
        std::cout << "  " << e.what() << std::endl;
        thrown = true;
    }
    check(thrown, "caught as MatrixException");

    thrown = false;
    try
    {
        Matrix bad(0, 0);
    }
    catch (const std::exception& e)
    {
        std::cout << "  " << e.what() << std::endl;
        thrown = true;
    }
    check(thrown, "caught as std::exception");
}

int main()
{
    testConstructor();
    testElementAccess();
    testCopy();
    testAssignment();
    testReferenceCounting();
    testComparison();
    testAddition();
    testSubtraction();
    testMultiplication();
    testStreams();
    testInvalidSize();
    testInvalidIndex();
    testDimensionMismatch();
    testReadErrors();
    testCatchAsBase();

    std::cout << "\npassed: " << passed << ", failed: " << failed << std::endl;
    return 0;
}

#pragma once
#include <vector>

// =============================================================
// Matrix
// -------------------------------------------------------------
// Matrix of doubles, stored row by row.
// Indices start at 0: get(0, 0) is the top-left element.
// =============================================================
class Matrix {
public:
    // Creates a rows x cols matrix filled with zeros.
    Matrix(int rows, int cols);

    // Returns the element at row i, column j.
    // const: reading does not change the matrix.
    double get(int i, int j) const;

    // Writes value at row i, column j.
    void set(int i, int j, double value);

    // Size of the matrix (not in the subject, needed for loops
    // in MonteCarlo and in the tests).
    int getNbRows() const;
    int getNbCols() const;

    // Returns a new matrix where rows and columns are swapped:
    // element (i, j) of this matrix becomes (j, i) of the result.
    Matrix transpose() const;

    // Returns the product (this) x (other).
    // Requires this->nbCols == other.nbRows; otherwise prints an
    // error and returns a zero matrix of size nbRows x other.nbCols.
    // other is passed by const reference: no copy, not modified.
    Matrix multiply(const Matrix& other) const;

    // Returns a new matrix that is the result of multiplying each element of this matrix by the scalar.
    Matrix homothetie(double scalar);
    
    // Prints the matrix to the console, one row per line.
    void display() const;

private:
    int nbRows;                              // number of rows
    int nbCols;                              // number of columns
    std::vector<std::vector<double>> data;   // data[i][j] = element (i, j)
};
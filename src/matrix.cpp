#include "matrix.h"
#include <iostream>

Matrix::Matrix(int rows, int cols)
    : nbRows(rows), nbCols(cols),
      data(rows, std::vector<double>(cols, 0.0)) {}

double Matrix::get(int i, int j) const {
    return data[i][j];
}

void Matrix::set(int i, int j, double value) {
    data[i][j] = value;
}

int Matrix::getNbRows() const {
    return nbRows;
}

int Matrix::getNbCols() const {
    return nbCols;
}

Matrix Matrix::transpose() const {
    // Maybe there is a more efficient way to do this
    Matrix result(nbCols, nbRows);
    for (int i = 0; i < nbRows; i++) {
        for (int j = 0; j < nbCols; j++) {
            result.set(j, i, data[i][j]);
        }
    }
    return result;
}

Matrix Matrix::multiply(const Matrix& other) const {
    Matrix result(nbRows, other.nbCols);
    if (nbCols != other.nbRows) {
        std::cerr << "Matrix::multiply: dimensions mismatch ("
                  << nbRows << "x" << nbCols << ") * ("
                  << other.nbRows << "x" << other.nbCols << ")" << std::endl;
        return result;
    }
    for (int i = 0; i < nbRows; i++) {
        for (int j = 0; j < other.nbCols; j++) {
            double sum = 0.0;
            for (int k = 0; k < nbCols; k++) {
                sum += data[i][k] * other.data[k][j];
            }
            result.set(i, j, sum);
        }
    }
    return result;
}

Matrix Matrix::homothetie(double scalar) {
    for (int i = 0; i < nbRows; i++) {
        for (int j = 0; j < nbCols; j++) {
            data[i][j] *= scalar;
        }
    }
    return *this;   
}

void Matrix::display() const {
    for (int i = 0; i < nbRows; i++) {
        std::cout << "(";
        for (int j = 0; j < nbCols; j++) {
            std::cout << data[i][j] << " ";
        }
        std::cout << ")" << std::endl;
    }
}
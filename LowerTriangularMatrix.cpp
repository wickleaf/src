#include <iostream>
#include "MatrixAlgebraSystem.hpp"
#include <vector>

using namespace std;
//Saqib Rehman (sr10128) OOP-L2

int getLowerTriangularIndex(const int row, const int col) {
    return row * (row + 1) / 2 + col;
}

LowerTriangularMatrix::LowerTriangularMatrix(const int size) : SquareMatrix(size) {
    if (size > 0) {
        elements.resize(size * (size + 1) / 2, 0.0);
    } else {
        elements.resize(0, 0.0);
    }
}

LowerTriangularMatrix::LowerTriangularMatrix(LowerTriangularMatrix const& other) {
    
    rows = other.getRows();
    cols = other.getCols();
    elements = other.elements; // Deep copy of the optimized vector
}

LowerTriangularMatrix LowerTriangularMatrix::operator+(const LowerTriangularMatrix& other) const {
    LowerTriangularMatrix result(rows); 

    if (rows != other.getRows() || cols != other.getCols()) {
        cout << "Matrices must have the same dimensions for addition." << endl;
        return result; 
    }

    for (size_t i = 0; i < elements.size(); i++) {
        result.elements[i] = elements[i] + other.elements[i];
    }

    return result;
}

LowerTriangularMatrix LowerTriangularMatrix::operator-(const LowerTriangularMatrix& other) const {
    LowerTriangularMatrix result(rows);

    if (rows != other.getRows() || cols != other.getCols()) {
        cout << "Matrices must have the same dimensions for subtraction." << endl;
        return result;
    }

    for (size_t i = 0; i < elements.size(); i++) {
        result.elements[i] = elements[i] - other.elements[i];
    }

    return result;
}

LowerTriangularMatrix LowerTriangularMatrix::operator*(const LowerTriangularMatrix& other) const {
    LowerTriangularMatrix result(rows);

    if (cols != other.getRows()) {
        cout << "Number of columns of first matrix must equal number of rows of second matrix for multiplication." << endl;
        return result;
    }

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j <= i; j++) { 
            double sum = 0.0;
            
            for (int k = j; k <= i; k++) {
                
                sum += getElement(i, k) * other.getElement(k, j);
            }
            result.setElement(i, j, sum);
        }
    }
    return result;
}

bool LowerTriangularMatrix::operator==(const LowerTriangularMatrix& other) const {
    if (rows != other.getRows() || cols != other.getCols()) {
        return false;
    }

    if (elements.size() != other.elements.size()) {
         return false;
    }
    
    for (size_t i = 0; i < elements.size(); i++) {
        if (elements[i] != other.elements[i]) {
            return false;
        }
    }
    return true;
}
double LowerTriangularMatrix::getElement(const int row, const int col) const {
    if (row < 0 || row >= rows || col < 0 || col >= cols) {
        return 0.0; 
    }
    
    if (col > row) {
        return 0.0;
    }
    
    int index = getLowerTriangularIndex(row, col);
    return elements[index];
}

void LowerTriangularMatrix::setElement(const int row, const int col, const double value) {
    if (row < 0 || row >= rows || col < 0 || col >= cols) {
        return; 
    }
    
    if (col > row) {
        return; 
    }

    int index = getLowerTriangularIndex(row, col);
    elements[index] = value;
}
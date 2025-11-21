#include <iostream>
#include "MatrixAlgebraSystem.hpp"
#include <vector>

using namespace std;
//Saqib Rehman (sr10128) OOP-L2

int getUpperTriangularIndex(const int row, const int col, const int n) {
    return n * row + col - (row * (row + 1) / 2);
}

UpperTriangularMatrix::UpperTriangularMatrix(const int size) : SquareMatrix(size) {
    if (size > 0) {
        elements.resize(size * (size + 1) / 2, 0.0);
    } else {
        elements.resize(0, 0.0);
    }
}

UpperTriangularMatrix::UpperTriangularMatrix(UpperTriangularMatrix const& other) {
    
    rows = other.getRows();
    cols = other.getCols();
    elements = other.elements; 
}

UpperTriangularMatrix UpperTriangularMatrix::operator+(const UpperTriangularMatrix& other) const {
    UpperTriangularMatrix result(rows); 

    if (rows != other.getRows() || cols != other.getCols()) {
        cout << "Matrices must have the same dimensions for addition." << endl;
        return result; 
    }

    for (size_t i = 0; i < elements.size(); i++) {
        result.elements[i] = elements[i] + other.elements[i];
    }

    return result;
}

UpperTriangularMatrix UpperTriangularMatrix::operator-(const UpperTriangularMatrix& other) const {
    UpperTriangularMatrix result(rows);

    if (rows != other.getRows() || cols != other.getCols()) {
        cout << "Matrices must have the same dimensions for subtraction." << endl;
        return result;
    }

    for (size_t i = 0; i < elements.size(); i++) {
        result.elements[i] = elements[i] - other.elements[i];
    }

    return result;
}

UpperTriangularMatrix UpperTriangularMatrix::operator*(const UpperTriangularMatrix& other) const {
    UpperTriangularMatrix result(rows);

    if (cols != other.getRows()) {
        cout << "Number of columns of first matrix must equal number of rows of second matrix for multiplication." << endl;
        return result;
    }

    for (int i = 0; i < rows; i++) {
        for (int j = i; j < cols; j++) {
            double sum = 0.0;
            
            for (int k = i; k <= j; k++) {

                sum += getElement(i, k) * other.getElement(k, j);
            }
            result.setElement(i, j, sum);
        }
    }
    return result;
}

bool UpperTriangularMatrix::operator==(const UpperTriangularMatrix& other) const {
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

double UpperTriangularMatrix::getElement(const int row, const int col) const {
    
    if (row < 0 || row >= rows || col < 0 || col >= cols) {
        return 0.0; 
    }

    if (row > col) {
        return 0.0;
    }

    int index = getUpperTriangularIndex(row, col, cols);

    if (index < 0 || index >= elements.size()) {
        return 0.0;
    }
    
    return elements[index];
}

void UpperTriangularMatrix::setElement(const int row, const int col, const double value) {
    
    if (row < 0 || row >= rows || col < 0 || col >= cols) {
        return; 
    }
    
    if (row > col) {
        return; 
    }
    
    int index = getUpperTriangularIndex(row, col, cols);

    if (index >= 0 && index < elements.size()) {
        elements[index] = value;
    }
}
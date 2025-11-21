#include <iostream>
#include "MatrixAlgebraSystem.hpp"
#include <vector>

using namespace std;
//Saqib Rehman (sr10128) OOP-L2

DiagonalMatrix::DiagonalMatrix(const int size) : SquareMatrix(size) {

    if (size > 0) {
        elements.resize(size, 0.0);
    } else {
        elements.resize(0, 0.0);
    }
}

DiagonalMatrix::DiagonalMatrix(DiagonalMatrix const& other) {
    rows = other.getRows();
    cols = other.getCols();
    elements = other.elements;
}

DiagonalMatrix DiagonalMatrix::operator+(const DiagonalMatrix& other) const {
    DiagonalMatrix result(rows); 

    if (rows != other.getRows() || cols != other.getCols()) {
        cout << "Matrices must have the same dimensions for addition." << endl;
        return result; 
    }

    for (int i = 0; i < rows; i++) {
        result.elements[i] = elements[i] + other.elements[i];
    }

    return result;
}

DiagonalMatrix DiagonalMatrix::operator-(const DiagonalMatrix& other) const {
    DiagonalMatrix result(rows);

    if (rows != other.getRows() || cols != other.getCols()) {
        cout << "Matrices must have the same dimensions for subtraction." << endl;
        return result;
    }

    for (int i = 0; i < rows; i++) {
        result.elements[i] = elements[i] - other.elements[i];
    }
    
    return result;
}

DiagonalMatrix DiagonalMatrix::operator*(const DiagonalMatrix& other) const {
    DiagonalMatrix result(rows);

    if (cols != other.getRows()) {
        cout << "Number of columns of first matrix must equal number of rows of second matrix for multiplication." << endl;
        return result;
    }

    for (int i = 0; i < rows; i++) {
        
        result.elements[i] = elements[i] * other.elements[i];
    }
    return result;
}

bool DiagonalMatrix::operator==(const DiagonalMatrix& other) const {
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

double DiagonalMatrix::getElement(const int row, const int col) const {
    
    if (row != col) {
        return 0.0;
    }
    
    return elements[row];
}

void DiagonalMatrix::setElement(const int row, const int col, const double value) {
    if (row != col) {
        return; 
    }
    elements[row] = value;
}
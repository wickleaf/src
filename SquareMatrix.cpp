#include <iostream>
#include "MatrixAlgebraSystem.hpp"
using namespace std;

//Saqib Rehman (sr10128) OOP-L2
// Square Matrix

SquareMatrix::SquareMatrix(const int size) : Matrix(size, size){
}
SquareMatrix::SquareMatrix(SquareMatrix const& other) : Matrix(other){
}
SquareMatrix SquareMatrix::operator+(const SquareMatrix& other) const{
    SquareMatrix result(rows);
    if (rows != other.getRows() || cols != other.getCols()) {
        cout<<"Matrices must have the same dimensions for addition."<<endl;
        return result;
    }
    
    for (int i = 0; i < rows * cols; i++) {
        // Using getElement to ensure safe access to protected members
        double val = elements[i] + other.getElement(i / cols, i % cols);
        result.setElement(i / cols, i % cols, val);
    }
    return result;
}
SquareMatrix SquareMatrix::operator-(const SquareMatrix& other) const{
    SquareMatrix result(rows);
    if (rows != other.getRows() || cols != other.getCols()) {
        cout<<"Matrices must have the same dimensions for subtraction."<<endl;
        return result;
    }
    
    for (int i = 0; i < rows * cols; i++) {
        double val = elements[i] - other.getElement(i / cols, i % cols);
        result.setElement(i / cols, i % cols, val);
    }
    return result;
}
SquareMatrix SquareMatrix::operator*(const SquareMatrix& other) const{
    SquareMatrix result(rows);
    if (cols != other.getRows()) {
        cout<<"Number of columns of first matrix must equal number of rows of second matrix for multiplication."<<endl;
        return result;
    }
    double sum = 0.0;
    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < other.getCols(); j++) {
            sum = 0.0;
            for(int k = 0; k < cols; k++) {
                sum += getElement(i, k) * other.getElement(k, j);
            }
            result.setElement(i, j, sum);
    }
    }
    return result;
}
bool SquareMatrix::operator==(const SquareMatrix& other) const{
    if (rows != other.getRows() || cols != other.getCols()) {
        return false;
    }
    else {
        for (int i = 0; i < rows * cols; i++) {
            if (elements[i] != other.getElement(i / cols, i % cols)) {
                return false;
            }
        }
    }
    return true;
}
double SquareMatrix::getElement(const int row, const int col) const{
    return elements[row * cols + col];
}
void SquareMatrix::setElement(const int row, const int col, const double value){
    elements[row * cols + col] = value;
}
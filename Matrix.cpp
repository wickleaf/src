#include <iostream>
#include "MatrixAlgebraSystem.hpp"
using namespace std;

//Saqib Rehman (sr10128) OOP-L2
//Reference: https://www.w3schools.com/cpp/cpp_ref_vector.asp

Matrix::Matrix(const int rows, const int cols){
    elements.resize(rows * cols, 0.0);
}
Matrix::Matrix(Matrix const& other){
    rows = other.getRows();
    cols = other.getCols();
    elements = other.elements;
}
Matrix Matrix::operator+(const Matrix& other) const{
    Matrix result(rows, cols);
    if (rows != other.getRows() || cols != other.getCols()) {
        cout<<"Matrices must have the same dimensions for addition."<<endl;
        return result;
    }
    
    for (int i = 0; i < rows * cols; i++) {
        result.elements[i] = elements[i] + other.elements[i];
    }
    return result;
}
Matrix Matrix::operator-(const Matrix& other) const{
    Matrix result(rows, cols);
    if (rows != other.getRows() || cols != other.getCols()) {
        cout<<"Matrices must have the same dimensions for subtraction."<<endl;
        return result;
    }
    
    for (int i = 0; i < rows * cols; i++) {
        result.elements[i] = elements[i] - other.elements[i];
    }
    return result;
}
int Matrix::getCols() const{
    return cols;
}
int Matrix::getRows() const{
    return rows;
}
int Matrix::getElementsSize() const{
    return elements.size();

}
double Matrix::getElement(const int row, const int col) const{
    return elements[row * cols + col];
}
void Matrix::setElement(const int row, const int col, const double value){
    elements[row * cols + col] = value;
}
Matrix Matrix::operator*(const Matrix& other) const{
    Matrix result(rows, other.getCols());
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
bool Matrix::operator==(const Matrix& other) const{
    if (rows != other.getRows() || cols != other.getCols()) {
        return false;
    }
    else {
        for (int i = 0; i < rows * cols; i++) {
            if (elements[i] != other.elements[i]) {
                return false;
            }
        }
    }
    return true;
}      
    
    
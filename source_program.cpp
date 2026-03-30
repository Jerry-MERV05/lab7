#include <iostream>
#include <fstream>
#include <string>

using namespace std;

const int SIZE = 4; // Global variable for matrix size

class Matrix {
private:
    int data[SIZE][SIZE]; // 2D array for matrix data (using int for simplicity)

public:
    // 1. Read values from a file into a matrix
    void readFromFile(ifstream& file);
    
    // 2. Display a matrix
    void display() const;
    
    // 3. Add two matrices (operator overloading for +)
    Matrix operator+(const Matrix& other) const;
    
    // 4. Multiply two matrices (operator overloading for *)
    Matrix operator*(const Matrix& other) const;
    
    // 5. Compute the sum of matrix diagonal elements
    int sumOfDiagonals() const;
    
    // 6. Swap matrix rows
    void swapRows(int row1, int row2);
};

// Implementation of Matrix member function readFromFile() to read values from a file into the matrix data array.
void Matrix::readFromFile(ifstream& file) {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            file >> data[i][j];
        }
    }
}

// Implementation of Matrix member function display() to print the matrix to the console.
void Matrix::display() const {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            cout << data[i][j] << " ";
        }
        cout << endl;
    }
}

// Implementation of Matrix member function operator+() to add two matrices and return the result as a new matrix.
Matrix Matrix::operator+(const Matrix& other) const {
    Matrix result;
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            result.data[i][j] = this->data[i][j] + other.data[i][j];
        }
    }
    return result;
}

// Implementation of Matrix member function operator*() to multiply two matrices and return the result as a new matrix.
Matrix Matrix::operator*(const Matrix& other) const {
    Matrix result;
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            result.data[i][j] = 0; // Initialize to zero
            for (int k = 0; k < SIZE; ++k) {
                result.data[i][j] += this->data[i][k] * other.data[k][j];
            }
        }
    }
    return result;
}

// Implementation of Matrix member function sumOfDiagonals() to compute the sum of the diagonal elements of the matrix.
int Matrix::sumOfDiagonals() const {
    int sum = 0;

    for (int i = 0; i < SIZE; i++) {
        sum += data[i][i]; // Diagonal from top-left to bottom-right
        sum += data[i][SIZE - 1 - i]; // Diagonal from top-right to bottom-left
    }

    return sum;
}

// Implementation of Matrix member function swapRows() to swap two rows of the matrix based on the provided row indices.
void Matrix::swapRows(int row1, int row2) {
    // Check if the provided row indices are valid
    if (row1 < 0 || row1 >= SIZE || row2 < 0 || row2 >= SIZE) {
        cerr << "Invalid row indices for swapping." << endl;
        return;
    }

    // Check if the rows to be swapped are the same
    if (row1 == row2) {
        cerr << "Cannot swap the same row." << endl;
        return;
    }

    // Swapping the rows elements
    for (int j = 0; j < SIZE; ++j) {
        int temp = data[row1][j];
        data[row1][j] = data[row2][j];
        data[row2][j] = temp;
    }
}

int main() {

    // get the filepath
    string filePath = "matrix-data.txt";

    // Open the file using ifstream
    ifstream file(filePath);
    if (!file.is_open()) {
        cerr << "Failed to open file: matrix-data.txt" << endl;

        return 1;
    }

    // Example usage:
    Matrix mat1;
    
    mat1.readFromFile(file);
    cout << "Matrix 1:" << endl;
    mat1.display();
    cout << endl;

    Matrix mat2;
    mat2.readFromFile(file);
    cout << "Matrix 2:" << endl;
    mat2.display();
    cout << endl;

    Matrix sum = mat1 + mat2;
    cout << "Sum of matrices:" << endl;
    sum.display();
    cout << endl;

    Matrix product = mat1 * mat2;
    cout << "Product of matrices:" << endl;
    product.display();
    cout << endl;

    cout << "Sum of diagonals of Matrix 1: " << mat1.sumOfDiagonals() << endl;
    cout << endl;
    
    mat1.swapRows(0, 2);
    cout << "Matrix 1 after swapping rows:" << endl;
    mat1.display();

    file.close(); // Close the file
    return 0;
}
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include "matrix.h"

Matrix::Matrix(int rows, int cols) : rows(rows), cols(cols) {
    entries = new double* [rows];
    for (int i = 0; i < rows; i++) {
        entries[i] = new double[cols]();
    }
}

Matrix::~Matrix() {
    for (int i = 0; i < rows; i++) {
        delete[] entries[i];
    }
    delete[] entries;
}

void Matrix::fill(int n) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            entries[i][j] = n;
        }
    }
}

void Matrix::print() const {
    std::cout << "Rows: " << rows << " Columns: " << cols << "\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            std::cout << entries[i][j] << " ";
        }
        std::cout << "\n";
    }
}

Matrix* Matrix::copy() const {
    Matrix* mat = new Matrix(rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            mat->entries[i][j] = entries[i][j];
        }
    }
    return mat;
}

Matrix* Matrix::load(const std::string& file_string) {
    std::ifstream file(file_string);
    int row, col;
    file >> row >> col;

    Matrix* m = new Matrix(row, col);
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            file >> m->entries[i][j];
        }
    }
    std::cout << "Successfully loaded matrix from " << file_string << "\n";
    return m;
}

void Matrix::save(const Matrix* m, const std::string& file_string) {
    std::ofstream file(file_string);
    file << m->rows << " " << m->cols << "\n";
    for (int i = 0; i < m->rows; i++) {
        for (int j = 0; j < m->cols; j++) {
            file << m->entries[i][j];
            if (j < m->cols - 1) file << " ";
            else file << "\n";
        }
    }
    std::cout << "Successfully saved matrix to " << file_string << "\n";
}

double Matrix::uniform_distribution(double low, double high) {
    static bool seeded = false;
    if (!seeded) {
        srand(time(nullptr));
        seeded = true;
    }
    double random = ((double)rand() / RAND_MAX);
    return low + random * (high - low);
}

void Matrix::randomize(int n) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            entries[i][j] = uniform_distribution(-1.0, 1.0);
        }
    }
}

int Matrix::argmax() const {
    if (rows != 1 && cols != 1) {
        std::cerr << "argmax only works on vectors\n";
        exit(1);
    }
    int size = (rows > 1) ? rows : cols;
    int max_idx = 0;
    double max_val = (rows > 1) ? entries[0][0] : entries[0][0];
    for (int i = 0; i < size; i++) {
        double val = (rows > 1) ? entries[i][0] : entries[0][i];
        if (val > max_val) {
            max_val = val;
            max_idx = i;
        }
    }
    return max_idx;
}

Matrix* Matrix::flatten(int axis) const {
    if (axis == 0) {
        Matrix* m = new Matrix(rows * cols, 1);
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                m->entries[i * cols + j][0] = entries[i][j];
            }
        }
        return m;
    }
    else if (axis == 1) {
        Matrix* m = new Matrix(1, rows * cols);
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                m->entries[0][i * cols + j] = entries[i][j];
            }
        }
        return m;
    }
    else {
        std::cerr << "axis must be 0 or 1\n";
        exit(1);
    }
}
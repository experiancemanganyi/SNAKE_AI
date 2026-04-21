#include "ops.h"
#include <iostream>
#include <cstdlib>
#include <cmath>

int check_dimensions(const Matrix* m1, const Matrix* m2) {
    return m1->rows == m2->rows && m1->cols == m2->cols;
}

Matrix* multiply(const Matrix* m1, const Matrix* m2) {
    if (check_dimensions(m1, m2)) {
        Matrix* m = new Matrix(m1->rows, m1->cols);
        for (int i = 0; i < m1->rows; i++) {
            for (int j = 0; j < m1->cols; j++) {
                m->entries[i][j] = m1->entries[i][j] * m2->entries[i][j];
            }
        }
        return m;
    }
    else {
        std::cerr << "Dimension mismatch in multiply\n";
        exit(1);
    }
}

Matrix* add(const Matrix* m1, const Matrix* m2) {
    if (check_dimensions(m1, m2)) {
        Matrix* m = new Matrix(m1->rows, m1->cols);
        for (int i = 0; i < m1->rows; i++) {
            for (int j = 0; j < m1->cols; j++) {
                m->entries[i][j] = m1->entries[i][j] + m2->entries[i][j];
            }
        }
        return m;
    }
    else {
        std::cerr << "Dimension mismatch in add\n";
        exit(1);
    }
}

Matrix* subtract(const Matrix* m1, const Matrix* m2) {
    if (check_dimensions(m1, m2)) {
        Matrix* m = new Matrix(m1->rows, m1->cols);
        for (int i = 0; i < m1->rows; i++) {
            for (int j = 0; j < m1->cols; j++) {
                m->entries[i][j] = m1->entries[i][j] - m2->entries[i][j];
            }
        }
        return m;
    }
    else {
        std::cerr << "Dimension mismatch in subtract\n";
        exit(1);
    }
}

Matrix* apply(double (*func)(double), const Matrix* m) {
    Matrix* mat = m->copy();
    for (int i = 0; i < m->rows; i++) {
        for (int j = 0; j < m->cols; j++) {
            mat->entries[i][j] = func(m->entries[i][j]);
        }
    }
    return mat;
}

Matrix* dot(const Matrix* m1, const Matrix* m2) {
    if (m1->cols == m2->rows) {
        Matrix* m = new Matrix(m1->rows, m2->cols);
        for (int i = 0; i < m1->rows; i++) {
            for (int j = 0; j < m2->cols; j++) {
                double sum = 0;
                for (int k = 0; k < m1->cols; k++) {
                    sum += m1->entries[i][k] * m2->entries[k][j];
                }
                m->entries[i][j] = sum;
            }
        }
        return m;
    }
    else {
        std::cerr << "Dimension mismatch in dot product\n";
        exit(1);
    }
}

Matrix* scale(double n, const Matrix* m) {
    Matrix* mat = m->copy();
    for (int i = 0; i < m->rows; i++) {
        for (int j = 0; j < m->cols; j++) {
            mat->entries[i][j] *= n;
        }
    }
    return mat;
}

Matrix* addScalar(double n, const Matrix* m) {
    Matrix* mat = m->copy();
    for (int i = 0; i < m->rows; i++) {
        for (int j = 0; j < m->cols; j++) {
            mat->entries[i][j] += n;
        }
    }
    return mat;
}

Matrix* transpose(const Matrix* m) {
    Matrix* mat = new Matrix(m->cols, m->rows);
    for (int i = 0; i < m->rows; i++) {
        for (int j = 0; j < m->cols; j++) {
            mat->entries[j][i] = m->entries[i][j];
        }
    }
    return mat;
}
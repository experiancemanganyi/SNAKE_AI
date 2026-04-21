#pragma once
#ifndef MATRIX_POINT_H
#define MATRIX_POINT_H

#include <string>

class Matrix {
public:
    int rows, cols;
    double** entries;

    Matrix(int rows, int cols);
    ~Matrix();
    void fill(int n);
    void print() const;
    Matrix* copy() const;
    static Matrix* load(const std::string& file_string);
    static void save(const Matrix* m, const std::string& file_string);
    static double uniform_distribution(double low, double high);
    void randomize(int n);
    int argmax() const;
    Matrix* flatten(int axis) const;
};

#endif
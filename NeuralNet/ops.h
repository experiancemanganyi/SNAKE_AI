#pragma once
#ifndef OPS_POINT_H
#define OPS_POINT_H

#include "matrix.h"

int check_dimensions(const Matrix* m1, const Matrix* m2);
Matrix* multiply(const Matrix* m1, const Matrix* m2);
Matrix* add(const Matrix* m1, const Matrix* m2);
Matrix* subtract(const Matrix* m1, const Matrix* m2);
Matrix* apply(double (*func)(double), const Matrix* m);
Matrix* dot(const Matrix* m1, const Matrix* m2);
Matrix* scale(double n, const Matrix* m);
Matrix* addScalar(double n, const Matrix* m);
Matrix* transpose(const Matrix* m);

#endif
#ifndef COMPLEX_MATH_H
#define COMPLEX_MATH_H

#include "Complex.h"

Complex makeComplex(double re, double im);
Complex fromTrigonometricForm(double modulus, double argument);

Complex addComplex(Complex a, Complex b);
Complex subtractComplex(Complex a, Complex b);
Complex multiplyComplex(Complex a, Complex b);
Complex divideComplex(Complex a, Complex b);

Complex conjugateOf(Complex z);
double squaredModulusOf(Complex z);
double modulusOf(Complex z);
double argumentOf(Complex z);
bool isZeroComplex(Complex z);

Complex powerOf(Complex z, int n);
int rootsOf(Complex z, int n, Complex roots[]);

CalcResult calculate(Operation op, Complex a, Complex b, int n);

#endif

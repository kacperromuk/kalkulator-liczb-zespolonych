#include "ComplexMath.h"

#include <cmath>

Complex makeComplex(double re, double im)
{
    Complex z;
    z.re = re;
    z.im = im;
    return z;
}

Complex fromTrigonometricForm(double modulus, double argument)
{
    return makeComplex(modulus * cos(argument), modulus * sin(argument));
}

Complex addComplex(Complex a, Complex b)
{
    return makeComplex(a.re + b.re, a.im + b.im);
}

Complex subtractComplex(Complex a, Complex b)
{
    return makeComplex(a.re - b.re, a.im - b.im);
}

Complex multiplyComplex(Complex a, Complex b)
{
    return makeComplex(a.re * b.re - a.im * b.im, a.re * b.im + a.im * b.re);
}

Complex divideComplex(Complex a, Complex b)
{
    double denominator = squaredModulusOf(b);
    double re = (a.re * b.re + a.im * b.im) / denominator;
    double im = (a.im * b.re - a.re * b.im) / denominator;
    return makeComplex(re, im);
}

Complex conjugateOf(Complex z)
{
    return makeComplex(z.re, -z.im);
}

double squaredModulusOf(Complex z)
{
    return z.re * z.re + z.im * z.im;
}

double modulusOf(Complex z)
{
    return sqrt(squaredModulusOf(z));
}

double argumentOf(Complex z)
{
    double argument = atan2(z.im, z.re);
    if (argument <= -PI) {
        argument = PI;
    }
    return argument;
}

bool isZeroComplex(Complex z)
{
    return squaredModulusOf(z) < EPS;
}

Complex powerOf(Complex z, int n)
{
    double modulus = pow(modulusOf(z), n);
    double argument = n * argumentOf(z);
    return fromTrigonometricForm(modulus, argument);
}

int rootsOf(Complex z, int n, Complex roots[])
{
    double modulus = pow(modulusOf(z), 1.0 / n);
    double argument = argumentOf(z);
    for (int k = 0; k < n; k++) {
        roots[k] = fromTrigonometricForm(modulus, (argument + 2.0 * PI * k) / n);
    }
    return n;
}

static CalcResult emptyResult()
{
    CalcResult result;
    result.ok = true;
    result.errorText = "";
    result.count = 0;
    for (int i = 0; i < MAX_ROOTS; i++) {
        result.values[i] = makeComplex(0.0, 0.0);
    }
    result.isReal = false;
    result.realValue = 0.0;
    return result;
}

static CalcResult errorResult(const char* errorText)
{
    CalcResult result = emptyResult();
    result.ok = false;
    result.errorText = errorText;
    return result;
}

static CalcResult complexResult(Complex z)
{
    CalcResult result = emptyResult();
    result.count = 1;
    result.values[0] = z;
    return result;
}

static CalcResult realResult(double value)
{
    CalcResult result = emptyResult();
    result.isReal = true;
    result.realValue = value;
    return result;
}

static CalcResult calculateDivide(Complex a, Complex b)
{
    if (isZeroComplex(b)) {
        return errorResult("Dzielenie przez zero");
    }
    return complexResult(divideComplex(a, b));
}

static CalcResult calculateArgument(Complex z)
{
    if (isZeroComplex(z)) {
        return errorResult("Argument liczby 0 jest nieokreślony");
    }
    return realResult(argumentOf(z));
}

static CalcResult calculatePower(Complex z, int n)
{
    if (n < MIN_POWER || n > MAX_POWER) {
        return errorResult("Wykładnik potęgi musi być z zakresu od -20 do 20");
    }
    if (n == 0) {
        return complexResult(makeComplex(1.0, 0.0));
    }
    if (isZeroComplex(z)) {
        if (n > 0) {
            return complexResult(makeComplex(0.0, 0.0));
        }
        return errorResult("Potęga liczby 0 o ujemnym wykładniku jest nieokreślona");
    }
    return complexResult(powerOf(z, n));
}

static CalcResult calculateRoot(Complex z, int n)
{
    if (n < MIN_ROOT_DEGREE || n > MAX_ROOT_DEGREE) {
        return errorResult("Stopień pierwiastka musi być z zakresu od 1 do 12");
    }
    if (isZeroComplex(z)) {
        return complexResult(makeComplex(0.0, 0.0));
    }
    CalcResult result = emptyResult();
    result.count = rootsOf(z, n, result.values);
    return result;
}

CalcResult calculate(Operation op, Complex a, Complex b, int n)
{
    switch (op) {
    case OP_ADD:
        return complexResult(addComplex(a, b));
    case OP_SUBTRACT:
        return complexResult(subtractComplex(a, b));
    case OP_MULTIPLY:
        return complexResult(multiplyComplex(a, b));
    case OP_DIVIDE:
        return calculateDivide(a, b);
    case OP_POWER:
        return calculatePower(a, n);
    case OP_ROOT:
        return calculateRoot(a, n);
    case OP_CONJUGATE:
        return complexResult(conjugateOf(a));
    case OP_MODULUS:
        return realResult(modulusOf(a));
    case OP_ARGUMENT:
        return calculateArgument(a);
    default:
        return errorResult("Nieznane działanie");
    }
}

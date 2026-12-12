#ifndef COMPLEX_H
#define COMPLEX_H

const double PI = 3.14159265358979323846;
const double EPS = 1e-12;

const int MAX_ROOTS = 12;
const int MIN_POWER = -20;
const int MAX_POWER = 20;
const int MIN_ROOT_DEGREE = 1;
const int MAX_ROOT_DEGREE = MAX_ROOTS;

struct Complex {
    double re;
    double im;
};

enum Operation {
    OP_ADD,
    OP_SUBTRACT,
    OP_MULTIPLY,
    OP_DIVIDE,
    OP_POWER,
    OP_ROOT,
    OP_CONJUGATE,
    OP_MODULUS,
    OP_ARGUMENT,
    OP_COUNT
};

const char* const OPERATION_NAMES[OP_COUNT] = {
    "Dodawanie",
    "Odejmowanie",
    "Mnożenie",
    "Dzielenie",
    "Potęgowanie",
    "Pierwiastkowanie",
    "Sprzężenie",
    "Moduł",
    "Argument"
};

struct CalcResult {
    bool ok;
    const char* errorText;
    int count;
    Complex values[MAX_ROOTS];
    bool isReal;
    double realValue;
};

#endif

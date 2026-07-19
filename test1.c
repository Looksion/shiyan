// Lexical Analyzer Test - Full Coverage
// (1) All keywords, operators, delimiters
// (2) Header files
// (3) printf / scanf statements
// (4) Floating point, scientific notation, signed numbers
// (5) Pointers and pointer operators
// (6) Structures and unions

#include <stdio.h>
#include <stdlib.h>

#define MAX 100

struct Student {
    int id;
    float score;
};

union Data {
    int i;
    float f;
};

int main() {
    // Keywords: int, float, char, if, else, while, for, return, break, continue, switch, case, default, do, struct, union, typedef, enum, sizeof, static, const, volatile, unsigned, signed, void, auto, register, extern, double, long, short
    int a = 10;
    float b = 3.14;
    char c = 'A';
    if (a > b) {
        a = a - 1;
    }
    else {
        b = b + 2.5;
    }
    while (a < 20) {
        a++;
        if (a == 15) break;
        continue;
    }
    for (int i = 0; i < 5; i++) {
        a -= i;
    }
    do {
        a--;
    } while (a > 0);

    // Operators: arithmetic (+ - * / %), logical (&& || !), relational (== != < > <= >=), bitwise (& | ^ ~ << >>), assignment (= += -= *= /= %= &= |= ^= <<= >>=)
    int x = 5, y = 2;
    int sum = x + y;
    int diff = x - y;
    int prod = x * y;
    int quot = x / y;
    int mod = x % y;
    int land = (x > 0) && (y > 0);
    int lor = (x > 0) || (y > 0);
    int lnot = !(x == 0);
    int eq = (x == y);
    int ne = (x != y);
    int lt = (x < y);
    int gt = (x > y);
    int le = (x <= y);
    int ge = (x >= y);
    int band = x & y;
    int bor = x | y;
    int bxor = x ^ y;
    int bnot = ~x;
    int shl = x << 1;
    int shr = x >> 1;
    x += 2;
    x -= 1;
    x *= 3;
    x /= 2;
    x %= 2;
    x &= 1;
    x |= 1;
    x ^= 1;
    x <<= 1;
    x >>= 1;

    // Delimiters: ; , ( ) { } [ ] . -> ? :
    int arr[5] = { 1,2,3,4,5 };
    struct Student s = { 101, 89.5 };
    union Data d;
    d.i = 100;
    char* str = "hello";
    int* ptr = &a;
    *ptr = 20;
    int result = (a > b) ? a : b;

    // printf and scanf statements
    printf("Enter an integer: ");
    scanf("%d", &x);
    printf("x = %d\n", x);

    // Floating point, scientific notation, signed numbers
    float f1 = .5;          // dot at start
    float f2 = 12.;         // dot at end
    float f3 = 1.23e-4;     // scientific notation
    float f4 = -5.5;        // negative number
    int n1 = +123;          // positive sign
    int n2 = -456;          // negative number
    float f5 = 3.14e+2;     // scientific with positive exponent
    float f6 = .5e-3;       // dot start + scientific

    // Pointers and pointer operators
    int* p = &x;
    int** pp = &p;
    int val = *p;
    int addr = (int)&x;
    struct Student* sp = &s;
    sp->id = 102;
    (*sp).score = 95.0;

    // Structures and unions
    struct Student s2;
    s2.id = 103;
    s2.score = 88.5;
    union Data d2;
    d2.f = 3.14;

    return 0;
}
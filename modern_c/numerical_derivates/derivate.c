#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Type definition fro clarity
typedef double (*MathFunction)(double);

// Function to calculate the derivative using central difference method
double derivative(MathFunction f, double x) {
    // h is a small step size. A value of 1e-7 is a total balance
    const double h = 1e-7;
    return (f(x + h) - f(x - h)) / (2.0 * h);
}

// Example functions to test the derivative function
double square(double x) {
    return x * x;
}

int main(void) {
    double x = 2.0;

    // Tets with the square function
    double d_square = derivative(square, x);
    printf("The derivative of x^2 at x = %.2f is approximately %.5f\n", x, d_square);

    // Test with sine function
    double x_rad = 1.04719755; // PI / 3
    double d_sin = derivative(sin, x_rad);
    double expected_d_sin = cos(x_rad);

    printf("The derivative of sin(x) at x = %.2f radians is approximately %.5f (expected: %.5f)\n", x_rad, d_sin, expected_d_sin);

    return EXIT_SUCCESS;
}

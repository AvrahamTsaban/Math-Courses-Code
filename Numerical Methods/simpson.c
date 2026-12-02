/* Calculate Simpson's rule for numerical integration of f(x) on [a, b].
 * clang @../clang_flags.txt ./simpson.c -lm -o ./simpson.exe
 * gcc @../gcc_flags.txt ./simpson.c -lm -o ./simpson.exe
 */
 
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define POINTS_NUM(n) (2 * n + 1) // Number of points for Simpson's rule
#define EXP_OF_TWO 3
#define A 1.0 // Lower limit of integration
#define B 2.0 // Upper limit of integration

static double f(double x) {
    return 1.0 / x; // Example function: f(x) = 1/x
}

static double* getPoints(int n, double a, double h) {
    double *points = (double *) malloc((size_t) POINTS_NUM(n) * sizeof(double));
    if (points == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    for (int j = 0; j < POINTS_NUM(n); j++) {
        points[j] = a + j * h;
    }
    return points;
}

static double getInternalSimpsonsSum(int n, double* points) {
    double sum = 0.0;
    for (int i = 0; i < POINTS_NUM(n); i++) {
        if (i == 0 || i == POINTS_NUM(n) - 1) {
            sum += f(points[i]); // First and last points
        } else if (i % 2 == 0) {
            sum += 2 * f(points[i]); // Even index
        } else {
            sum += 4 * f(points[i]); // Odd index
        }
    }
    return sum;
}

static double getSimpsonsRule(int n, double a, double b) {
    double h = (b - a) / (double) (2 * n); // Step size
    double *points = getPoints(n, a, h);
    double sum = getInternalSimpsonsSum(n, points);
    free(points);
    return (h / 3.0) * sum; // Final Simpson's rule approximation
}

int main(void) {
    double a = A; // Lower limit of integration
    double b = B; // Upper limit of integration
    double expectedValue = log(b) - log(a); // Expected value of the integral of f(x) = 1/x from a to b
    printf("Expected value of the integral of f(x) = 1/x from %g to %g: %g\n\n", a, b, expectedValue);

    for (int t = 0; t <= EXP_OF_TWO; t++) {
        int n = 1 << t; // 1, 2, 4, 8 subintervals
        double simpsonsSum = getSimpsonsRule(n, a, b);
        printf("Simpson's rule approximation with n=%d (%d subintervals):\nResult: %g\n", n, 2 * n, simpsonsSum);
        printf("Error: %g\n\n", fabs(expectedValue - simpsonsSum));
    }
}

/** Calculate the Riemann sum for a given function (f, represents the tangent derivative) on [a, b] with n subintervals.
 * The function f is the integrand, and the interval [a, b] is the domain of integration.
 * The integral should be as close as possible to  arctan(b) - arctan(a).
 * L sum represents the left Riemann sum, and M sum represents the midpoint Riemann sum.
 * T represents the trapezoidal sum.
 * 
 *  clang @../clang_flags.txt ./riemann.c -lm -o ./riemann.exe
 *  gcc @../gcc_flags.txt ./riemann.c -lm -o ./riemann.exe
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define A 0.0 // Lower limit of integration
#define B 1.0 // Upper limit of integration
#define Na 10  // Number of subintervals on first iteration
#define Nb 20  // Number of subintervals on second iteration

static double f(double x) {
    // f(x) = 1 / (1 + x^2)
    return (double) 1.0 / ((double) 1.0 + x * x);
}

static void getLeftPoints(int n, double h, double a, double points[]) {
    for (int j = 0; j < n; j++) {
        points[j] = a + j * h;
    }
}

static void getMidPoint(int n,  double h, double a, double points[]) {
    for (int j = 0; j < n; j++) {
        points[j] = a + (j + 0.5) * h;
    }
}

static double getRiemannSum(int n, double h, double points[]) {
    double nonWeightedSum = 0.0;
    for (int i = 0; i < n; i++) {
        nonWeightedSum += f(points[i]);
    }
    return nonWeightedSum * h;
}

static double getTrapezoidalSum(int n, double h, double a, double b) {
    // Actually calcolates Left Riemann sum for n-1 subintervals and adds the weighted sum of the endpoints
    int middlePointsCount = n - 1;
    double fictitiousA = a + h;
    double *fictitiousPoints = (double *) malloc((size_t) middlePointsCount * sizeof(double));
    if (fictitiousPoints == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    getLeftPoints(middlePointsCount, h, fictitiousA, fictitiousPoints);
    double interiorSum = getRiemannSum(middlePointsCount, h, fictitiousPoints);
    double endPointsSum = (f(a) + f(b)) * h / 2;
    free(fictitiousPoints);
    return interiorSum + endPointsSum;
}

static void printCorrectedApproximation(double midpointSum, double trapezoidalSum, double expectedVal) {
    /* try to use T_10 and M_10 to get better approximation. T error is about (-2) the M error, 
    so calculate (2 * M_10 + T_10) / 3, or  to get a better approximation, similar to Richardson extrapolation */
    double correctedSum = (2 * midpointSum + trapezoidalSum) / 3;
    printf("Corrected approximation based on (2M + T) / 3: ");
    printf("%g, Error: %g\n\n", correctedSum, fabs(expectedVal - correctedSum));
}

static void tryWithN(int n, double a, double b, double expectedVal) {
    double *leftPoints = (double *) malloc((size_t) n * sizeof(double));
    if (leftPoints == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    double *midPoints = (double *) malloc((size_t) n * sizeof(double));
    if (midPoints == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    double h = (double) (b - a) / n; // Width of each subinterval
    getLeftPoints(n, h, a, leftPoints);
    getMidPoint(n, h, a, midPoints);
    double leftSum = getRiemannSum(n, h, leftPoints);
    double midpointSum = getRiemannSum(n, h, midPoints);
    double trapezoidalSum = getTrapezoidalSum(n, h, a, b);
    free(leftPoints);
    free(midPoints);
    printf("For %d subintervals:\n", n);
    printf("Left Riemann Sum: %g, Error: %g\n", leftSum, fabs(expectedVal - leftSum));
    printf("Midpoint Riemann Sum: %g, Error: %g\n", midpointSum, fabs(expectedVal - midpointSum));
    printf("Trapezoidal Sum: %g, Error: %g\n", trapezoidalSum, fabs(expectedVal - trapezoidalSum));
    printCorrectedApproximation(midpointSum, trapezoidalSum, expectedVal);
    

}

int main(void) {
    double a = A; // Lower limit of integration
    double b = B; // Upper limit of integration

    double expectedVal = atan(b) - atan(a);
    printf("Expected Value (arctan(b) - arctan(a)): %g\n\n", atan(b) - atan(a));

    tryWithN(Na, a, b, expectedVal);
    tryWithN(Nb, a, b, expectedVal);

    return 0;
}

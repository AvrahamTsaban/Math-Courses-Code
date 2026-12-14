/** 
 * @file ex8_regression.c
 * @brief Implementation of linear regression using sine and cosine basis functions.
 * clang @../clang_flags.txt ./ex8_regression.c -lm -o ./ex8_regression.exe
 * gcc @../gcc_flags.txt ./ex8_regression.c -lm -o ./ex8_regression.exe
 */

#include <stdio.h>
#include <math.h>

#define TOL 1e-8
#define MAX_STEPS 100
#define NUM_START_POINTS 6
#define START_POINTS {0, 1, -2, 3, -0.5, 0.02}
#define NUM_N_ITERATIONS 4
#define X0 1.0

typedef struct Result {
    double fixedPoint;
    int iterations;
} Result;

static double g1(double x) {
    return sin(x);
}

static double g2(double x) {
    return cos(x);
}

static Result convergeToFixedPoint(double start, double (*g)(double), double tolerance, int maxIterations) {
    double x = start;
    for (int i = 0; i < maxIterations; ++i) {
        double nextX = g(x);
        if (fabs(nextX - x) < tolerance) {
            return (Result){nextX, i + 1}; // Converged to a fixed point
        }
        x = nextX;
    }
    return (Result){x, maxIterations}; // Return the last computed value if not converged
}

static double outputResults(const char *functionDescription, double start, Result result) {
    printf("Function %s starting from %g got to %g after %d iterations\n", functionDescription, start, result.fixedPoint, result.iterations);
    return result.fixedPoint;
}

static void ex_1a() {
    double start[NUM_START_POINTS] = START_POINTS; // Initial guess
    for (int i = 0; i < NUM_START_POINTS; ++i) {
        printf("Starting point: %g\n", start[i]);
        Result R1 = convergeToFixedPoint(start[i], g1, TOL, MAX_STEPS);
        outputResults("g1(x) = sin(x)", start[i], R1);

        Result R2 = convergeToFixedPoint(start[i], g2, TOL, MAX_STEPS);
        outputResults("g2(x) = cos(x)", start[i], R2);
    }
}
    
static void ex_1d () {
    int currentN = 1;
    while (currentN <= NUM_N_ITERATIONS) {
        double currentX = X0; // Initial guess
        int nextStop = (int) lround(pow(10, (double) currentN));
        for (int iteration = 0; iteration < nextStop; ++iteration) {
            currentX = g1(currentX);
        }
        double magnifiedX = currentX * sqrt((double) nextStop);
        outputResults("sin(x_n) * sqrt(n)", X0, (Result){magnifiedX, nextStop});
        currentN++;
    }
}


int main() {
    ex_1a();
    ex_1d();

    return 0;
}

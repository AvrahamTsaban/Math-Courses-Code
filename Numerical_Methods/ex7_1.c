/*
 * ex7_1.c
 *
 * This program implements the fixed-point iteration and Newton's method
 * for finding roots of the equation f(x) = x^3 - 2x + 1. It tests four
 * different iteration functions and three starting values, reporting
 * whether each case converges to a root, diverges, or reaches the iteration
 * limit without convergence.
 *
 * clang @../clang_flags.txt ./ex7_1.c -lm -o ./ex7_1.exe
 * gcc @../gcc_flags.txt ./ex7_1.c -lm -o ./ex7_1.exe
 * Output:
=========================================================================================
Fixed-Point & Newton Iterations (Tolerance: |x_n - r| < 1e-6, Divergence: |x_n| > 100)
=========================================================================================
g1   | x0 =   0.50 | Converged to r2 = (-1+sqrt5)/2 (0.61803399) in 6 iterations
g1   | x0 =   1.10 | Diverged after 5 iterations
g1   | x0 =  -1.50 | Diverged after 6 iterations
-----------------------------------------------------------------------------------------
g2   | x0 =   0.50 | Converged to r2 = (-1+sqrt5)/2 (0.61803399) in 21 iterations
g2   | x0 =   1.10 | Diverged after 6 iterations
g2   | x0 =  -1.50 | Converged to r2 = (-1+sqrt5)/2 (0.61803399) in 24 iterations
-----------------------------------------------------------------------------------------
g3   | x0 =   0.50 | Converged to r3 = (-1-sqrt5)/2 (-1.61803399) in 12 iterations
g3   | x0 =   1.10 | Converged to r1 = 1            (1.00000000) in 28 iterations
g3   | x0 =  -1.50 | Converged to r3 = (-1-sqrt5)/2 (-1.61803399) in 9 iterations
-----------------------------------------------------------------------------------------
g4   | x0 =   0.50 | Converged to r2 = (-1+sqrt5)/2 (0.61803399) in 3 iterations
g4   | x0 =   1.10 | Converged to r1 = 1            (1.00000000) in 4 iterations
g4   | x0 =  -1.50 | Converged to r3 = (-1-sqrt5)/2 (-1.61803399) in 3 iterations
-----------------------------------------------------------------------------------------
 */

#include <math.h>
#include <stdio.h>

#define TOL 1e-6
#define DIV_LIMIT 100.0
#define MAX_ITER 100000
#define START_COUNT 3
#define FALSE 0

typedef enum RootNumber {
    NO_ROOT = 0,
    ROOT_1 = 1,
    ROOT_2,
    ROOT_3,
    ROOT_COUNT = ROOT_3
} RootNumber;

typedef enum FunctionNumber {
    FUNCTION_G1 = 1,
    FUNCTION_G2,
    FUNCTION_G3,
    FUNCTION_G4,
    FUNCTION_COUNT = FUNCTION_G4
} FunctionNumber;

/* The equation being solved is f(x) = x^3 - 2x + 1. */
static double f(double x) {
    return (x * x * x) - (2.0 * x) + 1.0;
}

/* Derivative of f, used by Newton's method. */
static double df(double x) {
    return (3.0 * x * x) - 2.0;
}

/* Fixed-point iteration functions: each returns the next estimate. */
/* Rearrangement of f(x) = 0 as x = x^3 - x + 1. */
static double g1(double x) {
    return (x * x * x) - x + 1.0;
}

/* Rearrangement of f(x) = 0 as x = (x^3 + 1) / 2. */
static double g2(double x) {
    return ((x * x * x) + 1.0) / 2.0;
}

/* Rearrangement of f(x) = 0 as x = cbrt(2x - 1). */
static double g3(double x) {
    return cbrt((2.0 * x) - 1.0);
}

/* One Newton step; NAN signals that the derivative is zero. */
static double g4(double x) {
    const double derivative = df(x);
    if (fabs(derivative) < TOL) {
        return nan("");
    }
    return x - (f(x) / derivative);
}

/* Selects one of the four iteration methods by its displayed number. */
static double next_value(FunctionNumber function_number, double x) {
    switch (function_number) {
        case FUNCTION_G1:
            return g1(x);
        case FUNCTION_G2:
            return g2(x);
        case FUNCTION_G3:
            return g3(x);
        case FUNCTION_G4:
            return g4(x);
        default:
            return nan("");
    }
}

/* Roots of f(x) = 0, numbered in the order shown in the output. */
static double root_value(RootNumber root_number) {
    switch (root_number) {
        case NO_ROOT:
            return nan("");
        case ROOT_1:
            return 1.0;
        case ROOT_2:
            return (-1.0 + sqrt(5.0)) / 2.0;
        case ROOT_3:
            return (-1.0 - sqrt(5.0)) / 2.0;
        default:
            return nan("");
    }
}

/* Returns the matching root number, or zero when x is not close to a root. */
static RootNumber find_root(double x) {
    for (RootNumber root_number = ROOT_1;
         root_number <= ROOT_COUNT; ++root_number) {
        if (fabs(x - root_value(root_number)) < TOL) {
            return root_number;
        }
    }
    return NO_ROOT;
}

/* String literals have static storage duration, so these names remain valid. */
static const char *root_name(RootNumber root_number) {
    switch (root_number) {
        case NO_ROOT:
            return "unknown root";
        case ROOT_1:
            return "r1 = 1           ";
        case ROOT_2:
            return "r2 = (-1+sqrt5)/2";
        case ROOT_3:
            return "r3 = (-1-sqrt5)/2";
        default:
            return "unknown root";
    }
}

static void print_header(void) {
    printf("=========================================================================================\n");
    printf("Fixed-Point & Newton Iterations (Tolerance: |x_n - r| < 1e-6, Divergence: |x_n| > 100)\n");
    printf("=========================================================================================\n");
}

static void print_separator(void) {
    printf("-----------------------------------------------------------------------------------------\n");
}

static void print_converged(FunctionNumber function_number, double start,
                            RootNumber root_number, int iterations) {
    printf("g%d   | x0 = %6.2f | Converged to %s (%.8f) in %d iterations\n",
           function_number, start, root_name(root_number),
           root_value(root_number), iterations);
}

static void print_diverged(FunctionNumber function_number, double start,
                           int iterations) {
    printf("g%d   | x0 = %6.2f | Diverged after %d iterations\n",
           function_number, start, iterations);
}

static void print_iteration(int iteration, double x) {
    printf("       n = %d: x_n = %.12f\n", iteration, x);
}

static void print_iteration_limit(FunctionNumber function_number,
                                  double start, double last_x) {
    printf("g%d   | x0 = %6.2f | Did not converge or diverge within %d iterations (last x = %.6f)\n",
           function_number, start, MAX_ITER, last_x);
}

/* Runs one method from one starting value until it converges, diverges,
   or reaches the iteration limit. */
static void run_case(FunctionNumber function_number, double start, int verbose) {
    double x = start;

    for (int iteration = 0; iteration < MAX_ITER; ++iteration) {
        if (fabs(x) > DIV_LIMIT || !isfinite(x)) {
            print_diverged(function_number, start, iteration);
            return;
        }

        const RootNumber root_number = find_root(x);
        if (root_number != NO_ROOT) {
            print_converged(function_number, start, root_number, iteration);
            return;
        }

        if (verbose) {
            print_iteration(iteration, x);
        }

        x = next_value(function_number, x);
    }

    print_iteration_limit(function_number, start, x);
}

/* Runs all four methods for the three starting values used in the exercise. */
static void run_all_cases(void) {
    const double starts[] = {0.5, 1.1, -1.5};

    print_header();

    for (FunctionNumber function_number = FUNCTION_G1;
         function_number <= FUNCTION_COUNT; ++function_number) {
        for (int start_number = 0; start_number < START_COUNT; ++start_number) {
            run_case(function_number, starts[start_number], FALSE);
        }
        print_separator();
    }
}

int main(void) {
    run_all_cases();
    return 0;
}

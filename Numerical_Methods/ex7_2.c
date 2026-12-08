/* 
 * ex7_2.c
 *
 * This program approximates the root of the equation exp(x) - 3x = 0 using
 * Newton's method and the secant method. It prints a table of estimates and
 * errors for both methods.
 * clang @../clang_flags.txt ./ex7_2.c -lm -o ./ex7_2.exe
 * gcc @../gcc_flags.txt ./ex7_2.c -lm -o ./ex7_2.exe
 * 
 * Output:
Reference root r = 0.619061286735945

 n |   Newton x_n   | Newton |x_n - r|| |x_{n+1}-r|/|x_n-r|^2 |   Secant x_n   | Secant |x_n - r|
---+-----------------+-----------------+------------------------+----------------+-----------------
 0 |   0.0000000000 |    6.190613e-01 |              0.310673 |   0.0000000000 |    6.190613e-01
 1 |   0.5000000000 |    1.190613e-01 |              0.635009 |   1.0000000000 |    3.809387e-01
 2 |   0.6100596550 |    9.001632e-03 |              0.796094 |   0.7802027171 |    1.611414e-01
 3 |   0.6189967797 |    6.450699e-05 |              0.812427 |   0.4966786101 |    1.223827e-01
 4 |   0.6190612834 |    3.380632e-09 |          ---          |   0.6359522470 |    1.689096e-02
 5 |       ---      |       ---       |          ---          |   0.6205603912 |    1.499104e-03
 6 |       ---      |       ---       |          ---          |   0.6190402695 |    2.101727e-05
 7 |       ---      |       ---       |          ---          |   0.6190613124 |    2.564442e-08
 8 |       ---      |       ---       |          ---          |   0.6190612867 |    4.379830e-13
 */

#include <math.h>
#include <stdio.h>

#define TOL 1e-8
#define MAX_STEPS 32
#define ROOT_REFINEMENT_STEPS 20
#define ROOT_REFINEMENT_START 0.5
#define NEWTON_START 0.0
#define SECANT_START_PREVIOUS 0.0
#define SECANT_START_CURRENT 1.0
#define SECANT_INITIAL_STEPS 2

/* The equation whose root is approximated is exp(x) - 3x = 0. */
static double f(double x) {
    return exp(x) - (3.0 * x);
}

/* Derivative of f, used by Newton's method. */
static double df(double x) {
    return exp(x) - 3.0;
}

/* Refines a reference root with Newton's method. */
static double compute_reference_root(void) {
    double r = ROOT_REFINEMENT_START;
    for (int i = 0; i < ROOT_REFINEMENT_STEPS; ++i) {
        r -= f(r) / df(r);
    }
    return r;
}

/* Stores Newton estimates and their errors; returns the number of estimates. */
static int calculate_newton(double x_values[MAX_STEPS],
                            double errors[MAX_STEPS], double root) {
    int steps = 0;
    double x = NEWTON_START;

    while (steps < MAX_STEPS) {
        const double error = fabs(x - root);
        x_values[steps] = x;
        errors[steps] = error;
        ++steps;

        if (error < TOL) {
            break;
        }
        x -= f(x) / df(x);
    }

    return steps;
}

/* Stores secant estimates and their errors; returns the number of estimates. */
static int calculate_secant(double x_values[MAX_STEPS],
                            double errors[MAX_STEPS], double root) {
    double x_previous = SECANT_START_PREVIOUS;
    double x_current = SECANT_START_CURRENT;
    double f_previous = f(x_previous);
    double f_current = f(x_current);
    int steps = SECANT_INITIAL_STEPS;

    x_values[0] = x_previous;
    errors[0] = fabs(x_previous - root);
    x_values[1] = x_current;
    errors[1] = fabs(x_current - root);

    while (steps < MAX_STEPS && errors[steps - 1] >= TOL) {
        const double denominator = f_current - f_previous;
        if (fabs(denominator) < TOL) {
            break;
        }
        const double x_next =
            x_current - (f_current * (x_current - x_previous) / denominator);
        x_values[steps] = x_next;
        errors[steps] = fabs(x_next - root);
        ++steps;

        x_previous = x_current;
        f_previous = f_current;
        x_current = x_next;
        f_current = f(x_current);
    }

    return steps;
}

static void print_header(double root) {
    printf("Reference root r = %.15g\n\n", root);
    printf(" n |   Newton x_n   | Newton |x_n - r|| |x_{n+1}-r|/|x_n-r|^2 |   Secant x_n   | Secant |x_n - r|\n");
    printf("---+-----------------+-----------------+------------------------+----------------+-----------------\n");
}

static void print_rows(const double newton_x[MAX_STEPS],
                       const double newton_err[MAX_STEPS], int newton_steps,
                       const double secant_x[MAX_STEPS],
                       const double secant_err[MAX_STEPS], int secant_steps) {
    const int total_rows =
        (newton_steps > secant_steps) ? newton_steps : secant_steps;

    for (int n = 0; n < total_rows; ++n) {
        printf("%2d | ", n);

        if (n < newton_steps) {
            printf("%14.10f | %15.6e | ", newton_x[n], newton_err[n]);
        } else {
            printf("      ---      |       ---       | ");
        }

        if ((n + 1 < newton_steps) && (newton_err[n] > 0.0)) {
            const double ratio = newton_err[n + 1] / (newton_err[n] * newton_err[n]);
            printf("%21.6f | ", ratio);
        } else {
            printf("         ---          | ");
        }

        if (n < secant_steps) {
            printf("%14.10f | %15.6e\n", secant_x[n], secant_err[n]);
        } else {
            printf("      ---      |       ---\n");
        }
    }
}

int main(void) {
    const double root = compute_reference_root();
    double newton_x[MAX_STEPS];
    double newton_err[MAX_STEPS];
    double secant_x[MAX_STEPS];
    double secant_err[MAX_STEPS];

    const int newton_steps =
        calculate_newton(newton_x, newton_err, root);
    const int secant_steps =
        calculate_secant(secant_x, secant_err, root);

    print_header(root);
    print_rows(newton_x, newton_err, newton_steps,
               secant_x, secant_err, secant_steps);

    return 0;
}

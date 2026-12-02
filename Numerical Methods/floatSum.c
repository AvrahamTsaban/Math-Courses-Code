/** calculates the harmonic sum on float32 format until the sum "converges" to a constant value,
 * i.e. the sum does not change anymore (for precision issues of float32 format) 
 * I compile and run it with:
 gcc @../gcc_flags.txt -Wno-float-equal ./floatSum.c -lm -o ./floatSum.exe
 clang @../clang_flags.txt -Wno-float-equal ./floatSum.c -lm -o ./floatSum.exe
 */

#include <stdio.h>
#include <time.h>

static int calculateHarmonicSum_float() {
    clock_t start = clock();
    float sum = 0.0f;
    float lastSum = -1.0f; // initialize to a value that is not equal to the initial sum
    int steps = 1;
    int nextReport = 1;

    while (sum != lastSum) {
        lastSum = sum;
        sum += 1.0f / (float)steps;
        if (steps  == nextReport) {
            // Print progress
            printf("step %d, Sum: %f\n", steps, (double) sum);
            nextReport *= 3;
        }
        ++steps;
    }
    printf("\nFinal sum: %f\n", (double) sum);
    float elapsed = (float) (clock() - start) / CLOCKS_PER_SEC;
    printf("Achieved after %d steps, Time: %f seconds\n", steps - 1, (double) elapsed);
    return 0;
}

/*
static int calculateHarmonicSum_double() {
    clock_t start = clock();
    double sum = 0.0;
    double lastSum = -1.0; // initialize to a value that is not equal to the initial sum
    long long steps = 1;
    long long nextReport = 1000000;
    while (sum != lastSum) {
        lastSum = sum;
        sum += 1.0 / (double)steps;
        if (steps == nextReport) {
            // Print progress
            printf("step %lld, Sum: %f\n", steps, (double) sum);
            printf("Time elapsed: %f seconds\n", (double) (clock() - start) / CLOCKS_PER_SEC);
            nextReport *= 5;
        }
        ++steps;
    }
    printf("Final sum: %f\nAchieved after %lld steps, ", (double) sum, steps - 1);
    printf("Time: %f seconds\n", (double) (clock() - start) / CLOCKS_PER_SEC);
    return 0;
}
*/

int main(void) {
    return calculateHarmonicSum_float();
}

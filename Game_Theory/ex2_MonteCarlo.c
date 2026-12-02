/**
 * compile with:
   clang @../clang_flags.txt ./ex2_MonteCarlo.c -o ./ex2_MonteCarlo.exe && chmod +x ./ex2_MonteCarlo.exe && ./ex2_MonteCarlo.exe
 * or
   gcc  @../gcc_flags.txt  ./ex2_MonteCarlo.c -o ./ex2_MonteCarlo.exe && chmod +x ./ex2_MonteCarlo.exe && ./ex2_MonteCarlo.exe
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3 // Number of possible actions for each player
#define NUM_SIMULATIONS 10000 // Number of simulations to run

/*
 * Simulate possible results of a kicker-goalie game using a grid search over
 * mixed strategies.
 */

static const float MATRIX[SIZE][SIZE] = {
    {0.5f, 0.75f, 0.75f},
    {1.0f, 0.5f, 0.75f},
    {1.0f, 0.75f, 0.5f}
};

// xS, yS for safe strategies
static const float xS[SIZE] = {0.6f, 0.2f, 0.2f};
static const float yS[SIZE] = {0.2f, 0.4f, 0.4f};
// xR, yR for random strategies
static const float R[SIZE] = {1.0f / 3.0f, 1.0f / 3.0f, 1.0f / 3.0f};
// xT for special strategy Tailored for exercise 2's requirements
static const float xT[SIZE] = {2.0f / 3.0f, 0.0f, 1.0f / 3.0f};

static int selectAction(const float strategy[SIZE]) {
    int randInt = rand();
    float randNum = (float) randInt / (float) RAND_MAX;
    float cumulative = 0.0f;

    for (int i = 0; i < SIZE; ++i) {
        cumulative += strategy[i];
        if (randNum <= cumulative) {
            return i;
        }
    }

    return SIZE - 1;
}

static int tryKick(float chance) {
    int randInt = rand();
    float randNum = (float) randInt / (float) RAND_MAX;
    return randNum <= chance;
}

static int oneSimulation(const float matrix[SIZE][SIZE], const float x[SIZE], const float y[SIZE]) {
    // Randomly select actions for both players based on their strategies
    int player1Action = selectAction(x);
    int player2Action = selectAction(y);

    // Check if the kick is successful
    return tryKick(matrix[player1Action][player2Action])? 1 : 0;
}

static float montecarlo(const float matrix[SIZE][SIZE], const float x[SIZE], const float y[SIZE], int numSimulations) {
    int totalPayoff = 0;
    int nextReport = 1;

    for (int i = 0; i < numSimulations; ++i) {
        // Accumulate the payoff for player 1
        totalPayoff += oneSimulation(matrix, x, y);

        if (i + 1 == nextReport || i + 1 == numSimulations) {
            float averagePayoff = (float) (totalPayoff) / ((float)(i + 1));
            printf("Average payoff after %d/%d simulations: %g\n", i + 1, numSimulations, (double) averagePayoff);

            if (nextReport <= numSimulations / 10) {
                nextReport *= 3;
            }
        }
    }

    // Return the average payoff over all simulations
    return (float) (totalPayoff) / ((float) numSimulations);
}

static void printResults(float averagePayoff, int numSimulations, const char* strategyName) {
    printf("Average payoff for player 1 (%s strategy) over %d simulations: %g\n\n", strategyName, numSimulations, (double) averagePayoff);
}

int main(void) {
    srand((unsigned)time(NULL));
    float averagePayoff = montecarlo(MATRIX, xS, yS, NUM_SIMULATIONS);
    printResults(averagePayoff, NUM_SIMULATIONS, "safe");
    averagePayoff = montecarlo(MATRIX, R, R, NUM_SIMULATIONS);
    printResults(averagePayoff, NUM_SIMULATIONS, "random");
    averagePayoff = montecarlo(MATRIX, xT, yS, NUM_SIMULATIONS);
    printResults(averagePayoff, NUM_SIMULATIONS, "tailored");
    return 0;
}

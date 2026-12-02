/**
 * compile with:
   gcc @../gcc_flags.txt  ./ex2_BruteForce.c -lm -o ./ex2_BruteForce.exe && chmod +x ./ex2_BruteForce.exe && ./ex2_BruteForce.exe
   clang @../clang_flags.txt  ./ex2_BruteForce.c -lm -o ./ex2_BruteForce.exe && chmod +x ./ex2_BruteForce.exe && ./ex2_BruteForce.exe
 */


#include <math.h>
#include <stdio.h>

#define SIZE 3
#define GRID_STEPS 10

/*
 * Simulate possible results of a kicker-goalie game using a grid search over
 * mixed strategies.
 */
enum Action { LEFT, CENTRE, RIGHT };

static const float MATRIX[SIZE][SIZE] = {
    {0.5f, 0.75f, 0.75f},
    {1.0f, 0.5f, 0.75f},
    {1.0f, 0.75f, 0.5f}
};

/*
 * Return the smallest expected payoff player 1 can receive when using
 * strategy against the matrix columns. Player 2 can choose any mixed
 * strategy, but the minimum of a linear payoff is attained by a pure column.
 */
static float getWorstCasePayoff(const float matrix[SIZE][SIZE], const float strategy[SIZE], int size) {
    float worstCasePayoff = INFINITY;

    for (int column = 0; column < size; ++column) {
        float expectedPayoff = 0.0f;

        for (int row = 0; row < size; ++row) {
            expectedPayoff += strategy[row] * matrix[row][column];
        }

        if (expectedPayoff < worstCasePayoff) {
            worstCasePayoff = expectedPayoff;
        }
    }

    return worstCasePayoff;
}

/*
 * Find the strategy that maximizes player 1's worst-case expected payoff.
 * The search is performed on a grid whose probabilities are multiples of
 * 1 / GRID_STEPS.
 */
static float getMaxMin(const float matrix[SIZE][SIZE], float bestStrategy[SIZE]) {
    float maxMinValue = -INFINITY;

    /*
     * Use integer grid points instead of repeatedly adding 0.1.
     * This avoids floating-point errors in the loop conditions.
     */
    for (int left = 0; left <= GRID_STEPS; ++left) {
        for (int centre = 0; centre <= GRID_STEPS - left; ++centre) {
            int right = GRID_STEPS - left - centre;
            float p1Strategy[SIZE] = {
                (float) left / (float) GRID_STEPS,
                (float) centre / (float) GRID_STEPS,
                (float) right / (float) GRID_STEPS
            };

            const float localMinValue =
                getWorstCasePayoff(matrix, p1Strategy, SIZE);

            if (localMinValue > maxMinValue) {
                maxMinValue = localMinValue;
                for (int action = 0; action < SIZE; ++action) {
                    bestStrategy[action] = p1Strategy[action];
                }
            }
        }
    }

    return maxMinValue;
}

int main(void) {
    float player1Strategy[SIZE];
    float player2Strategy[SIZE];
    float negativeTranspose[SIZE][SIZE];

    /*
     * To calculate player 2's minimax strategy with the same maximin
     * function, negate and transpose the payoff matrix:
     *
     *   player 2 minimizes player 1's payoff
     *   = player 2 maximizes the negated payoff.
     *
     * Transposing exchanges rows and columns, so player 2's strategies can
     * be treated as the row strategies expected by getMaxMin.
     */
    for (int row = 0; row < SIZE; ++row) {
        for (int column = 0; column < SIZE; ++column) {
            negativeTranspose[column][row] = -MATRIX[row][column];
        }
    }

    const float player1Value =
        getMaxMin(MATRIX, player1Strategy);
    const float negativePlayer2Value =
        getMaxMin(negativeTranspose, player2Strategy);
    const float player2Value = -negativePlayer2Value;

    printf("Player 1's maximin value: %g\n", (double) player1Value);
    printf("Best strategy for player 1: "
           "left = %g, centre = %g, right = %g\n",
           (double) player1Strategy[LEFT],
           (double) player1Strategy[CENTRE],
           (double) player1Strategy[RIGHT]);

    printf("Player 2's minimax value: %g\n", (double) player2Value);
    printf("Best strategy for player 2: "
           "left = %g, centre = %g, right = %g\n",
           (double) player2Strategy[LEFT],
           (double) player2Strategy[CENTRE],
           (double) player2Strategy[RIGHT]);

    return 0;
}

/*
 * mul.c - Matrix multiply C = A * B
 *
 * Each multiply function must have a prototype of the form:
 * void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);
 *
 * A multiply function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);

/*
 * mul_submit - This is the solution multiply function that you will be
 *     graded on for Part C of the assignment. Do not change the
 *     description string "Multiply submission", as the driver searches
 *     for that string to identify the multiply function to be graded.
 *     C starts out holding garbage, so every element of C must be written.
 */
char mul_submit_desc[] = "Multiply submission";


void mul_submit(int M, int N,
                int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, l, p;

    int sum[3][4];

    int r0, r1, r2, v;

    /* Process one 3x4 output tile at a time */
    for (i = 0; i < N; i += 3) {
        for (j = 0; j < N; j += 4) {

            /* Initialize local accumulators */
            for (p = 0; p < 3; p++) {
                for (l = 0; l < 4; l++) {
                    sum[p][l] = 0;
                }
            }

            /* Accumulate the output tile */
            for (k = 0; k < M; k++) {

                r0 = A[i][k];
                r1 = (i + 1 < N) ? A[i + 1][k] : 0;
                r2 = (i + 2 < N) ? A[i + 2][k] : 0;

                for (l = 0; l < 4 && j + l < N; l++) {
                    v = B[k][j + l];

                    sum[0][l] += r0 * v;
                    sum[1][l] += r1 * v;
                    sum[2][l] += r2 * v;
                }
            }

            for (p = 0; p < 3 && i + p < N; p++) {
                for (l = 0; l < 4 && j + l < N; l++) {
                    C[i + p][j + l] = sum[p][l];
                }
            }
        }
    }
}



/*
 * mul - A simple baseline multiply function, not optimized for the cache.
 */
char mul_desc[] = "Simple i-j-k multiply";
void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            tmp = 0;
            for (k = 0; k < M; k++)
                tmp += A[i][k] * B[k][j];
            C[i][j] = tmp;
        }
    }
}

/*
 * registerFunctions - This function registers your multiply functions
 *     with the driver. At runtime, the driver will evaluate each of the
 *     registered functions and summarize their performance. This is a
 *     handy way to experiment with different multiply strategies.
 */


char mul_ikj_desc[] = "Loop reordered i-k-j";

void mul_ikj(int M, int N,
             int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, r;

    for (i = 0; i < N; i++) {

        for (j = 0; j < N; j++) {
            C[i][j] = 0;
        }

        for (k = 0; k < M; k++) {
            r = A[i][k];

            for (j = 0; j < N; j++) {
                C[i][j] += r * B[k][j];
            }
        }
    }
}

void registerFunctions()
{
    registerMulFunction(mul_submit, mul_submit_desc);

    registerMulFunction(mul, mul_desc);

    registerMulFunction(mul_ikj, mul_ikj_desc);
}

/*
 * is_mul - This helper function checks if C is the product of A and B.
 *     You can check the correctness of your multiply by calling it
 *     before returning from the multiply function.
 */
int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, num;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            num = 0;
            for (k = 0; k < M; k++)
                num += A[i][k] * B[k][j];
            if (num != C[i][j])
                return 0;
        }
    }
    return 1;
}

/*
 * trans.c - Matrix transpose B = A^T
 *
 * Each transpose function must have a prototype of the form:
 * void trans(int M, int N, int A[N][M], int B[M][N]);
 *
 * A transpose function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_transpose(int M, int N, int A[N][M], int B[M][N]);

/*
 * transpose_submit - This is the solution transpose function that you
 *     will be graded on for Part B of the assignment. Do not change
 *     the description string "Transpose submission", as the driver
 *     searches for that string to identify the transpose function to
 *     be graded.
 */
char transpose_submit_desc[] = "Transpose submission";
void transpose_submit(int M, int N, int A[N][M], int B[M][N])
{   int r, c, i, k;
    int tmp[8];

    for (c = 0; c < M; c += 8) {
        for (r = 0; r < N; r += 8) {
            if (M != 64 || N != 64) {
                for (i = r; i < r + 8 && i < N; ++i) {
                    for (k = 0; k < 8 && c + k < M; ++k)
                        tmp[k] = A[i][c + k];

                    for (k = 0; k < 8 && c + k < M; ++k)
                        B[c + k][i] = tmp[k];
                }
                continue;
            }

            for (i = 0; i < 4; ++i) {
                for (k = 0; k < 8; ++k)
                    tmp[k] = A[r + i][c + k];

                for (k = 0; k < 4; ++k) {
                    B[c + k][r + i]     = tmp[k];
                    B[c + k][r + 4 + i] = tmp[4 + k];
                }
            }
            
            for (i = 0; i < 4; ++i) {
                for (k = 0; k < 4; ++k)
                    tmp[k] = A[r + 4 + k][c + i];
                for (k = 0; k < 4; ++k)
                    tmp[4 + k] = B[c + i][r + 4 + k];

                for (k = 0; k < 4; ++k)
                    B[c + i][r + 4 + k] = tmp[k];
                for (k = 0; k < 4; ++k)
                    B[c + 4 + i][r + k] = tmp[4 + k];
            }

            for (i = 4; i < 8; ++i) {
                for (k = 4; k < 8; ++k)
                    tmp[k] = A[r + i][c + k];
                for (k = 4; k < 8; ++k)
                    B[c + k][r + i] = tmp[k];
            }
        }
    }
}

/*
 * You can define additional transpose functions below. We've defined
 * a simple one below to help you get started.
 */

/*
 * trans - A simple baseline transpose function, not optimized for the cache.
 */
char trans_desc[] = "Simple row-wise scan transpose";
void trans(int M, int N, int A[N][M], int B[M][N])
{
    int i, j, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            tmp = A[i][j];
            B[j][i] = tmp;
        }
    }

}

/*
 * registerFunctions - This function registers your transpose
 *     functions with the driver.  At runtime, the driver will
 *     evaluate each of the registered functions and summarize their
 *     performance. This is a handy way to experiment with different
 *     transpose strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerTransFunction(transpose_submit, transpose_submit_desc);

    /* Register any additional transpose functions */
    registerTransFunction(trans, trans_desc);

}

/*
 * is_transpose - This helper function checks if B is the transpose of
 *     A. You can check the correctness of your transpose by calling
 *     it before returning from the transpose function.
 */
int is_transpose(int M, int N, int A[N][M], int B[M][N])
{
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; ++j) {
            if (A[i][j] != B[j][i]) {
                return 0;
            }
        }
    }
    return 1;
}


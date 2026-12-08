
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

#define N 4

int main(int argc, char *argv[])
{
    int rank, size;
    int A[N][N], B[N][N], C[N][N];

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Check whether rows can be divided equally
    if (N % size != 0)
    {
        if (rank == 0)
            printf("Number of processes must divide %d.\n", N);

        MPI_Finalize();
        return 0;
    }

    int rows = N / size;

    int local_A[rows][N];
    int local_C[rows][N];

    // Root process initializes matrices
    if (rank == 0)
    {
        int tempA[N][N] = {
            {1, 2, 3, 4},
            {5, 6, 7, 8},
            {9, 10, 11, 12},
            {13, 14, 15, 16}
        };

        int tempB[N][N] = {
            {1, 2, 3, 4},
            {5, 6, 7, 8},
            {9, 10, 11, 12},
            {13, 14, 15, 16}
        };

        for (int i = 0; i < N; i++)
        {
            for (int j = 0; j < N; j++)
            {
                A[i][j] = tempA[i][j];
                B[i][j] = tempB[i][j];
            }
        }
    }

    // Distribute rows of matrix A
    MPI_Scatter(A, rows * N, MPI_INT,
                local_A, rows * N, MPI_INT,
                0, MPI_COMM_WORLD);

    // Broadcast matrix B to all processes
    MPI_Bcast(B, N * N, MPI_INT, 0, MPI_COMM_WORLD);

    // Each process calculates its assigned rows
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < N; j++)
        {
            local_C[i][j] = 0;

            for (int k = 0; k < N; k++)
            {
                local_C[i][j] += local_A[i][k] * B[k][j];
            }
        }
    }

    // Collect partial results at root process
    MPI_Gather(local_C, rows * N, MPI_INT,
               C, rows * N, MPI_INT,
               0, MPI_COMM_WORLD);

    // Display final result
    if (rank == 0)
    {
        printf("\nResultant Matrix C:\n");

        for (int i = 0; i < N; i++)
        {
            for (int j = 0; j < N; j++)
            {
                printf("%d\t", C[i][j]);
            }
            printf("\n");
        }
    }

    MPI_Finalize();

    return 0;
}

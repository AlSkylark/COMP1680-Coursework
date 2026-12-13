#include <math.h>
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITER 2e6 // 2,000,000

typedef enum
{
    FALSE,
    TRUE
} BOOLEAN;

int main(int argc, char *argv[])
{

    if (argc < 5 || strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0)
    {
        fprintf(stderr, "Usage: %s <nx> <ny> <tolerance> <nthreads> <OPTIONAL -wop (without printing result)> <OPTIONAL -wg (with Gauss-Seidel)>\n", argv[0]);
        return 1;
    }

    const int nx = atoi(argv[1]);
    const int ny = atoi(argv[2]);
    const double tol = atof(argv[3]);

    // thread allocation
    const int nthreads = atoi(argv[4]);
    omp_set_num_threads(nthreads);

    double (*t)[ny + 2] = malloc((nx + 2) * sizeof *t);
    double (*tnew)[ny + 2] = malloc((nx + 2) * sizeof *tnew);
    if (t == NULL || tnew == NULL)
    {
        fprintf(stderr, "Could not allocate memory for a %d x %d grid\n", nx, ny);
        return 1;
    }

    BOOLEAN withPrinting = TRUE;
    BOOLEAN withGauss = FALSE;

    for (int i = 5; i < argc; i++)
    {
        if (strcmp(argv[i], "-wop") == 0)
        {
            withPrinting = FALSE;
        }
        else if (strcmp(argv[i], "-wg") == 0)
        {
            withGauss = TRUE;
        }
    }

    if (withPrinting == TRUE)
    {
        printf("--- 2D Jacobi Solver ---\n");
        printf("Grid size (interior): %d x %d\n", nx, ny);
        printf("Tolerance: %g\n\n", tol);
    }

    //  Initial guess for all interior points
    for (int i = 0; i < nx + 2; i++)
    {
        for (int j = 0; j < ny + 2; j++)
        {
            t[i][j] = 30.0;
        }
    }

    // Set boundary conditions
    for (int i = 1; i <= nx + 1; i++)
    {
        t[i][0] = 30.0;      // left
        t[i][ny + 1] = 28.0; // right
    }
    for (int j = 0; j <= ny; j++)
    {
        t[0][j] = 15.0;     // top
        t[nx + 1][j] = 5.0; // bottom
    }

    int iter = 0;
    double difmax = 1e6; // 1,000,000

    double start, end;
    // Start timer
    start = omp_get_wtime();

    while (difmax > tol && iter < MAX_ITER)
    {
        iter++;

        if (!withGauss)
        { // Jacobi
            difmax = 0.0;
            #pragma omp parallel default(shared)
            {
                #pragma omp for schedule(static) reduction(max : difmax)
                for (int i = 1; i <= nx; i++)
                {
                    for (int j = 1; j <= ny; j++)
                    {
                        tnew[i][j] = (t[i - 1][j] + t[i + 1][j] + t[i][j - 1] + t[i][j + 1]) / 4.0;
                        double diff = fabs(tnew[i][j] - t[i][j]);
                        if (diff > difmax)
                        {
                            difmax = diff;
                        }
                    }
                }

                #pragma omp for schedule(static)
                for (int i = 1; i <= nx; i++)
                {
                    for (int j = 1; j <= ny; j++)
                    {
                        t[i][j] = tnew[i][j];
                    }
                }
            }
        }
        else
        { // Gauss-Seidel
            difmax = 0.0;
            #pragma omp parallel default(shared)
            {
                //red
                #pragma omp for schedule(static) reduction(max:difmax)
                for (int i = 1; i <= nx; i++)
                {
                    for (int j = 1; j <= ny; j++)
                    {
                        if((i + j) % 2 == 0){
                            double current = t[i][j];
                            t[i][j] = (t[i - 1][j] + t[i + 1][j] + t[i][j - 1] + t[i][j + 1]) / 4.0;
        
                            double diff = fabs(t[i][j] - current);
                            if (diff > difmax)
                            {
                                difmax = diff;
                            }
                        }
                    }
                }

                //black
                #pragma omp for schedule(static) reduction(max:difmax)
                for (int i = 1; i <= nx; i++)
                {
                    for (int j = 1; j <= ny; j++)
                    {
                        if((i + j) % 2 != 0){
                            double current = t[i][j];
                            t[i][j] = (t[i - 1][j] + t[i + 1][j] + t[i][j - 1] + t[i][j + 1]) / 4.0;
        
                            double diff = fabs(t[i][j] - current);
                            if (diff > difmax)
                            {
                                difmax = diff;
                            }
                        }
                    }
                }
            }
        }
    }

    // finish timer
    end = omp_get_wtime();
    double elapsed = end - start;

    if (withPrinting == TRUE)
    {
        if (difmax > tol)
        {
            printf("Reached the iteration limit (%d) with a final max difference of %g\n", iter, difmax);
        }
        else
        {
            printf("Solver converged in %d iterations with a final max difference of %g\n", iter, difmax);
        }

        printf("It took %.9f seconds to execute. \n", elapsed);
        printf("\n--- Final Temperature ---\n");
        for (int i = 0; i < nx + 2; i++)
        {
            for (int j = 0; j < ny + 2; j++)
            {
                printf("%8.3f ", t[i][j]);
            }
            printf("\n");
        }
    }
    else
    {
        printf("i=%d,dif=%g,tol=%g,t=%.9f\n", iter, difmax, tol, elapsed);
    }

    free(t);
    free(tnew);
    return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int containsGs(char *toSearch, char *toFind)
{
    char *res = strstr(toSearch, toFind);

    if (res != NULL)
    {
        return 1;
    }

    return 0;
}

int main(int argc, char *argv[])
{
    FILE *newFile;
    newFile = fopen("results_p.csv", "w");
    // size, optimisation, algorithm, threads, iterations, difference, tolerance, time
    fprintf(newFile, "size,optimisation,algorithm,threads,iterations,difference,tolerance,time\n");

    for (int nArgs = 1; nArgs < argc; nArgs++)
    {
        FILE *fptr;
        char *file = argv[nArgs];
        fptr = fopen(file, "r");
        if (fptr == NULL)
        {
            printf("Error! File not found.\n");
            exit(1);
        }

        char algo[3] = "jc";
        if (containsGs(file, "gs") == 1)
        {
            strcpy(algo, "gs");
        }

        printf("Extracting %s...\n", file);

        int size = 0;
        char opt[8] = "";
        int threads = 1;
        char line[256];
        while (fgets(line, sizeof line, fptr) != NULL)
        {
            int iters;
            double dif, tol, t;
            if (sscanf(line, "Size %d", &size) == 1)
                continue;
            if (sscanf(line, "Optimisation %7s", opt) == 1)
                continue;
            if (sscanf(line, "Threads %d", &threads) == 1)
                continue;
            if (sscanf(line, "i=%d,dif=%lf,tol=%lf,t=%lf", &iters, &dif, &tol, &t))
            {
                fprintf(newFile, "%d,\" %s\",%s,%d,%d,%g,%g,%.9f\n",
                        size, opt, algo, threads, iters, dif, tol, t);
            }
        }

        fclose(fptr); // Close the file
        printf("Done!\n");
    }

    fclose(newFile);
    return 0;
}
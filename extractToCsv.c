#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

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
    // size, optimisation, algorithm, iterations, difference, tolerance, time
    fprintf(newFile, "size,optimisation,algorithm,iterations,difference,tolerance,time\n");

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

        int ch;
        size_t n = 0;
        char size[5] = {0};
        char opt[4] = {0};
        char algo[3] = "jc";
        char line[100] = {0};
        char data[20] = {0};
        int finding = 0;
        int skipPrinting = 0;
        if (containsGs(file, "gs") == 1)
        {
            strcpy(algo, "gs");
        }

        printf("Extracting %s...", file);
        while ((ch = fgetc(fptr)) != EOF)
        {
            if (ch != '\n')
            {
                // if S then till first numeric, record number till x char into size str
                if (ch == 'S')
                {
                    while ((ch = fgetc(fptr)) != 'x')
                    {
                        if (!isdigit(ch))
                            continue;
                        if (n < sizeof size - 1)
                        {
                            size[n++] = (char)ch;
                        }
                        size[n] = '\0';
                    }
                    n = 0;
                    skipPrinting = 1;
                }

                // if O then find - and record till \n
                if (ch == 'O')
                {
                    finding = 1;
                    while ((ch = fgetc(fptr)) != '\n')
                    {
                        if (ch != '-' && finding == 1)
                            continue;
                        finding = 0;
                        if (n < sizeof opt - 1)
                        {
                            opt[n++] = (char)ch;
                        }
                        opt[n] = '\0';
                    }
                    n = 0;
                }

                //= is data till , or /n then is new line then copy
                // fill data loop
                if (ch == 'i' || ch == 't' || ch == 'd')
                {
                    finding = 1;
                    while ((ch = fgetc(fptr)) != ',' && ch != '\n' && ch != EOF)
                    {
                        if (ch != '=' && finding == 1)
                            continue;
                        finding = 0;
                        if (ch == '=')
                            continue;
                        if (n < sizeof data - 1)
                        {
                            data[n++] = (char)ch;
                            data[n] = '\0';
                        }
                    }
                    n = 0;

                    strcat(line, data);
                    if (ch == ',')
                    {
                        strcat(line, ",");
                    }
                    else
                    {
                        goto printline;
                    }

                    data[0] = '\0';
                }
            }
            else
            {
            printline:
                if (skipPrinting == 0)
                {
                    fprintf(newFile, "%s,%s,%s,%s\n", size, opt, algo, line);
                    line[0] = '\0';
                }
                else
                {
                    skipPrinting = 0;
                }
            }
        }

        fclose(fptr); // Close the file
        printf("Done!");
        fprintf(newFile, "%s", line);
    }

    fclose(newFile);
    return 0;
}
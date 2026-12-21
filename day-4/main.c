#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 256
#define BARCODECOLORCOUNT 6

char bcc[BARCODECOLORCOUNT] = {'r', 'o', 'y', 'g', 'b', 'v'};

int valueInArray(char value, char *arr, size_t n)
{
    for(size_t i = 0; i < n; i++)
    {
        if(arr[i] == value)
            return 1;
    }
    return 0;
}

static int findPatternLength (char *pattern)
{
    int size = 0;
    for(size_t i = 0; i < sizeof(pattern); i++)
    {
        if (valueInArray(pattern[i], bcc, BARCODECOLORCOUNT) || pattern[i] == '?')
            size++;
    }

    return size;
}

static int matchesCurrentPattern (char *pattern, char *line)
{
    int patternLength = findPatternLength(pattern);
    // check that the pattern matches the current line input
    for (int i = 0; i < sizeof(line); i++)
    {
        printf("Line[%d]: %c\n", i, line[i]);
        printf("Pattern[%d]: %c\n", i % patternLength, pattern[i % patternLength]);

        if(line[i] != pattern[i % patternLength])
            return 0;
    }
    return 1;
}

static void findBarcodeMatch (char *line, size_t length)
{
    int patternLength = 0;
    char pattern[MAX_SIZE] = {' '};

    for (size_t i = 0; i < length; i++)
    {
        if (line[i] != line[i+1])
        {
            pattern[patternLength] = line[i];
            patternLength++;
        }

        if (matchesCurrentPattern(pattern, line))
            break;

    }
    printf("CurrentPattern: %s\n", pattern);
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s <input file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *f = fopen(argv[1], "r");
    if (f == NULL)
    {
        perror("fopen");
        return EXIT_FAILURE;
    }

    char line[MAX_SIZE];
    while (fgets(line, sizeof line, f) != NULL)
    {
        line[strcspn(line, "\n")] = '\0'; // strip the newline
        // TODO: parse and handle one line
        // printf("%s", line);
        findBarcodeMatch(line, strlen(line));
    }

    fclose(f);
    return EXIT_SUCCESS;
}
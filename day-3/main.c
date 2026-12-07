#include <stdio.h>
#include <stdlib.h>

#define size 141 // Change depending on how many rows and columns are in the input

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

    char petrichor[size][size];
    int c;
    int numberOfSquares = 0;
    int xPos = 0;
    int yPos = 0;

    while ((c = fgetc(f)) != EOF)
    {
        if(c == '\n' || c == '\r')
            continue;

        if (yPos > size)
            break;

        if((char)c == '.' || (char)c == '#')
            petrichor[yPos][xPos] = (char)c;

        xPos++;
        if (xPos == size)
        {
            xPos = 0;
            yPos++;
        }
    }

    fclose(f);

    for (int startRow = 0; startRow < size; startRow++)
    {
        for (int startCol = 0; startCol < size; startCol++)
        {
            if (petrichor[startRow][startCol] == '#')
            {
                for (int added = 1; added < size; added++)
                {
                    if (startRow + added == size || startCol + added == size)
                        break;
                    if (petrichor[startRow][startCol + added] == '#' && petrichor[startRow + added][startCol] == '#' && petrichor[startRow + added][startCol + added] == '#')
                    {
                        numberOfSquares++;
                    }
                }
            }
        }
    }

    printf("\nNumber of Squares: %d", numberOfSquares);

    return EXIT_SUCCESS;
}
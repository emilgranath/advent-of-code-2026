#include <stdio.h>
#include <stdlib.h>

#define size 141 // Change depending on how many rows and columns are in the input

char petrichor[size][size];

static int isTree(int row, int col)
{
    if (row < 0 || row >= size || col < 0 || col >= size)
        return 0;
    return petrichor[row][col] == '#';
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

    int c;
    int numberOfSquares = 0;
    int xPos = 0;
    int yPos = 0;

    while ((c = fgetc(f)) != EOF)
    {
        if (c == '\n' || c == '\r')
            continue;

        if (yPos > size)
            break;

        if ((char)c == '.' || (char)c == '#')
            petrichor[yPos][xPos] = (char)c;

        xPos++;
        if (xPos == size)
        {
            xPos = 0;
            yPos++;
        }
    }

    fclose(f);

    for (int row = 0; row < size; row++)
    {
        for (int col = 0; col < size; col++)
        {
            if (!isTree(row, col))
                continue;

            for (int dr = 1; dr < size; dr++)
            {
                for (int dc = 0; dc < size; dc++)
                {
                    if (isTree(row + dr, col + dc) &&
                        isTree(row - dc, col + dr) &&
                        isTree(row + dr - dc, col + dc + dr))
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
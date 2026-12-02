#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WAYPOINT_LENGTH 6

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s <input file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char waypoints[6] = {'r', 'o', 'y', 'g', 'b', 'v'};

    FILE *f = fopen(argv[1], "r");
    if (f == NULL)
    {
        perror("fopen");
        return EXIT_FAILURE;
    }

    char c;
    int waypointPointer = 0;
    int numberOfStepsTaken = 0;
    while ((c = fgetc(f)) != EOF)
    {
        do {
            waypointPointer = (numberOfStepsTaken + 1) % 6;
            numberOfStepsTaken++;
        } while(c != waypoints[waypointPointer]);
    }
    fclose(f);

    printf("Total number of steps: %d", numberOfStepsTaken);

    return EXIT_SUCCESS;
}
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
    int counts[6] = {0};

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

        for(int i = 0; i < 6; i++)
        {
            if(c == waypoints[i])
            {
                counts[i]++;
                break;
            }
        }
    }
    fclose(f);

    printf("Total number of steps: %d\n", numberOfStepsTaken);

    const int order[] = {0, 5, 4, 3, 2, 1};
    long long steps = 0;
    int position = 0;

    for (int j = 0; j < 6; j++) {
        int target = order[j];

        while (counts[target] > 0) {
            do {
                position = (position + 1) % 6;
                steps++;
            } while (position != target);

            counts[target]--;
        }
    }

    printf("Total number of steps: %lld\n", steps);

    return EXIT_SUCCESS;
}
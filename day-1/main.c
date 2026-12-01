#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct
{
    int number;
    int count;
} Item;

int compare_items_high(const void *a, const void *b)
{
    Item item1 = *(const Item*)a;
    Item item2 = *(const Item*)b;
    if(item1.count < item2.count)
        return 1;
    if(item1.count > item2.count)
        return -1;
    return 0;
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

    Item items[MAX_SIZE];

    // Populate the list
    for (int i = 0; i < MAX_SIZE; i++)
    {
        items[i].number = i;
        items[i].count = 0;
    }

    char line[256];
    while (fgets(line, sizeof line, f) != NULL)
    {
        line[strcspn(line, "\n")] = '\0';   // strip the newline
        int number = atoi(line);

        items[number].count++;
    }
    fclose(f);

    qsort(items, MAX_SIZE, sizeof *items, compare_items_high);

    int mostCommonFactor = items[0].number * items[1].number * items[2].number;
    printf("day 1 part 1: %d\n", mostCommonFactor);

    int j = MAX_SIZE - 1;
    while(j >= 0 && items[j].count == 0)
        j--;

    int leastCommonFactor = items[j].number * items[j-1].number * items[j-2].number;
    printf("day 1 part 2: %d\n", leastCommonFactor);
    
    return EXIT_SUCCESS;
}
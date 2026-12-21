#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 256
#define BARCODECOLORCOUNT 6

// Returns 1 if a repeating pattern of length k can produce the barcode.
static int worksForK(const char *line, int len, int k)
{
    char slot[MAX_SIZE];
    memset(slot, '?', sizeof(slot));   // '?' = "no color seen yet for this slot"

    for (int i = 0; i < len; i++)
    {
        if (line[i] == '?')
            continue;                   // unknown color: no constraint

        int s = i % k;
        if (slot[s] == '?')
            slot[s] = line[i];          // first known color for this slot
        else if (slot[s] != line[i])
            return 0;                 // two different known colors share a slot
    }
    return 1;
}

static int cheapestPattern(const char *line, int len)
{
    for (int k = 1; k <= len; k++)
        if (worksForK(line, len, k))
            return k;
    return len; // never reached, but keeps the compiler happy
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s <input file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    long long total = 0;

    FILE *f = fopen(argv[1], "r");
    if (f == NULL)
    {
        perror("fopen");
        return EXIT_FAILURE;
    }

    char line[MAX_SIZE];
    while (fgets(line, sizeof line, f) != NULL)
    {
        line[strcspn(line, "\r\n")] = '\0'; // strip the newline
        // TODO: parse and handle one line
        // printf("%s", line);
        int len = (int)strlen(line);
        if(len == 0)
            continue;
        total += cheapestPattern(line, len);

    }
    printf("Total: %d\n", total);
    
    fclose(f);
    return EXIT_SUCCESS;
}
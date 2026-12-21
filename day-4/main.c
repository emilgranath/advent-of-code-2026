#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 30000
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

// Returns a malloc'd string with all newlines removed, or NULL on error.
// The caller must free() it.
static char *readFileNoNewlines(const char *path, size_t *outLen)
{
    FILE *f = fopen(path, "rb");
    if (f == NULL)
    {
        perror("fopen");
        return NULL;
    }

    // Find the file size so we know how much memory to ask for
    if (fseek(f, 0, SEEK_END) != 0)
    {
        fclose(f);
        return NULL;
    }
    long fileSize = ftell(f);
    if (fileSize < 0)
    {
        fclose(f);
        return NULL;
    }
    rewind(f);

    char *buffer = malloc((size_t)fileSize + 1); // +1 for the '\0'
    if (buffer == NULL)
    {
        fclose(f);
        return NULL;
    }

    // Copy characters, skipping line breaks
    size_t len = 0;
    int c;
    while ((c = fgetc(f)) != EOF)
    {
        if (c == '\n' || c == '\r')
            continue;
        buffer[len++] = (char)c;
    }
    buffer[len] = '\0';

    fclose(f);

    if (outLen != NULL)
        *outLen = len;
    return buffer;
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s <input file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    long long total = 0;

    FILE *f = fopen(argv[1], "rb");
    if (f == NULL)
    {
        perror("fopen");
        return EXIT_FAILURE;
    }

    char line[MAX_SIZE];
    
    while (fgets(line, sizeof line, f) != NULL)
    {
        line[strcspn(line, "\r\n")] = '\0';
        int len = (int)strlen(line);
        if(len == 0)
            continue;
        total += cheapestPattern(line, len);
    }

    printf("Part 1 total: %lld\n", total);

    // Reset for solving part 2
    total = 0;

    size_t len;
    char *text = readFileNoNewlines(argv[1], &len);

    if(text == NULL)
        return EXIT_FAILURE;

    total += cheapestPattern(text, len);

    free(text);

    printf("Part 2 total: %lld\n", total);

    return EXIT_SUCCESS;
}
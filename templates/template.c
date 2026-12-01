#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

    char line[256];
    while (fgets(line, sizeof line, f) != NULL)
    {
        line[strcspn(line, "\n")] = '\0';   // strip the newline
        // TODO: parse and handle one line
        printf("%s", line);
    }

    fclose(f);
    return EXIT_SUCCESS;
}
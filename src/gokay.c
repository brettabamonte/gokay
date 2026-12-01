
#include "gokay.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define STDIN 0

__attribute__((noreturn)) static void usage(void)
{
    puts("Gokay " VERSION_STRING
         " usage:\n"
         "\n"
         "[Read from file]\n"
         "\tgokay -f <key file>\n\n"
         "[Read from stdin]\n"
         "\tcat [src-file] | gokay\n");
    exit(254);
}

int main(int argc, char **argv)
{
    FILE *fp;
    int ch;
    char *src_path;

    if (argc > 3)
        usage();

    switch (argc)
    {
        case 3:
        {
            if ((strcmp(argv[1], "-f")) == 0)
                src_path = argv[2];
            else
                usage();
        } break;
        case 1:
        {
            src_path = NULL;
        } break;
        default:
        {
            usage();
        }
    }

    if (src_path)
    {
        if ((fp = fopen(src_path, "r")) == NULL)
        {
            fprintf(stderr, "Unable to open source file: %s\n", src_path);
            return 1;
        }
    }
    else
    {
        if ((fp = fdopen(STDIN, "r")) == NULL)
        {
            fprintf(stderr, "Unable to read from stdin\n");
            return 1;
        }

    }

    while ((ch = fgetc(fp)) != EOF)
    {
        printf("%c", (char)ch);
    }

    fclose(fp);

	return 0;
}

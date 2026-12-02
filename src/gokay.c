
#include "gokay.h"
#include "lexer.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(_WIN32) || defined(_WIN64)
    #include <io.h>
#else
    #include <unistd.h>
#endif

#define STDIN 0

#if defined(_WIN32) || defined(_WIN64)
    #define COMPILER_INTRINSIC __declspec(noreturn)
#else
    #define COMPILER_INTRINSIC __attribute__((noreturn))
#endif

COMPILER_INTRINSIC static void usage(void)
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
    unsigned char buf[1];
    size_t bytes_read;
    char *src_path;
    Lexer *lexer;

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
        if ((fp = fopen(src_path, "rb")) == NULL)
        {
            fprintf(stderr, "Unable to open source file: %s\n", src_path);
            return 1;
        }
    }
    else
    {
        if ((fp = fdopen(STDIN, "rb")) == NULL)
        {
            fprintf(stderr, "Unable to read from stdin\n");
            return 1;
        }

    }

    if ((lexer = lexer_new()) == NULL)
    {
        perror("lexer_new creation");
        return 1;
    }
    
    while((bytes_read = fread(buf, sizeof(*buf), 1, fp)))
    {
        lexer_run(lexer, buf, bytes_read);
    }

    fclose(fp);

	return 0;
}

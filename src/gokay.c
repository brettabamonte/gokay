
#include "gokay.h"
#include "lexer.h"

#define STDIN       0
#define CHUNK_SIZE  1024

static int fill_buf(void *dst, FILE *fp, int file_size, int pos);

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
    FILE    *fp;
    u8      buf[CHUNK_SIZE];
    size_t  bytes_read;
    long    file_size, file_pos;
    char    *src_path;
    Lexer   lexer;

    file_size = file_pos = 0;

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

    // open file stream
    if (src_path)
    {
        char file_path[2048];
        utils_build_path_relative(file_path, src_path, strlen(src_path));
        if ((fp = fopen(file_path, "rb")) == NULL)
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

    // get file length
    fseek(fp, 0L, SEEK_END);
    if ((file_size = ftell(fp)) == -1)
    {
        perror("getting file size");
        return 1;
    }
    rewind(fp);

    lexer_init(&lexer, fp, buf, CHUNK_SIZE, file_size, &fill_buf);
    lexer_run(&lexer);

    fclose(fp);

	return 0;
}


static int fill_buf(void *dst, FILE *fp, int file_size, int pos)
{
    int remaining, btread, bread;
    remaining = file_size - pos;
    btread = remaining >= CHUNK_SIZE ? CHUNK_SIZE : remaining;

    if ((bread = fread(dst, 1, btread, fp)) == 0)
    {
        if (feof(fp))
            return 0;
        else
            return -1; //TODO: better err handling?
    }

    if (bread < CHUNK_SIZE)
        memset((char*)dst+bread, '\0', CHUNK_SIZE - bread);

    return bread;
}

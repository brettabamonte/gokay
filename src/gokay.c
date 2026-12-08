
#include "gokay.h"

#define STDIN               0
#define TOKEN_CIR_BUF_SIZE  64
#define CHUNK_SIZE          4096
#define BUF_SIZE            2<<20 //128 MB


static int fill_buf(void *dst, size_t dst_size, FILE *fp, size_t f_size)
{
    int remaining, btread, bread, i;

    bread = i = remaining = btread = 0;

    do {
        bread += i;
        remaining = f_size - bread;
        btread = remaining >= CHUNK_SIZE ? CHUNK_SIZE : remaining;
    } while((i = fread((u8 *)dst+bread, 1, btread, fp)) > 0);

    if (i == 0)
        if (!feof(fp))
            return -1; //TODO: better err handling?

    if (dst_size > bread)
        memset((char*)dst+bread, '\0', dst_size - bread);

    return bread;
}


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
    FILE        *fp;
    u8          *buf;
    long        file_size;
    char        *src_path;
    Lexer       lexer;
    Parser      parser;
    RingBuf     ring_buf;
    SymbolTable symbol_table;
    Token       tokens[TOKEN_CIR_BUF_SIZE];

    buf = (u8 *)malloc(sizeof(*buf) * BUF_SIZE);
    file_size = 0;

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

    fill_buf(buf, BUF_SIZE, fp, file_size);

    ringbuf_init(&ring_buf, &tokens, TOKEN_CIR_BUF_SIZE);
    symbol_table_init(&symbol_table);
    lexer_init(&lexer, &ring_buf, &symbol_table, buf, file_size);
    parser_init(&parser, &ring_buf, &symbol_table);

    #ifdef WIN
        HANDLE lexer_thread = CreateThread(NULL, 0, &lexer_run, &lexer, 0, NULL); //TODO: should we get thread id ?
        HANDLE parser_thread = CreateThread(NULL, 0, &parser_run, &parser, 0, NULL); //TODO: should we get thread id ?
        const HANDLE threads[2] = { lexer_thread, parser_thread };
        int thread_res = WaitForMultipleObjects(2, threads, 1, INFINITE);
        switch (thread_res)
        {
            case WAIT_ABANDONED_0:
            {
                fprintf(stderr, "lexer thread has abandoned mutex object.");
            } break;
            case WAIT_ABANDONED_0 + 1:
            {
                fprintf(stderr, "parser thread has abandoned mutex object.");
            } break;
            case WAIT_TIMEOUT:
            {
                fprintf(stderr, "threads didnt complete in time.");
            } break;
            case WAIT_FAILED:
            {
                int failing_thread_err_code = GetLastError();
                fprintf(stderr, "thread failed with error code: %d");
            } break;
        }
    #elif POSIX
        fprintf(stderr, "multi threaded lexical analysis not implemented.");
    #else
        fprintf(stderr, "wtf did u do");
    #endif

    fclose(fp);

	return 0;
}


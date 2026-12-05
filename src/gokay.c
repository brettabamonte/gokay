
#include "gokay.h"

#define STDIN               0
#define CHUNK_SIZE          1024
#define TOKEN_CIR_BUF_SIZE  64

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
    Parser  parser;
    Lexer   lexer;
    Token   tokens[TOKEN_CIR_BUF_SIZE];
    RingBuf ring_buf;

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

    ringbuf_init(&ring_buf, &tokens, TOKEN_CIR_BUF_SIZE, sizeof(*tokens));
    lexer_init(&lexer, fp, &ring_buf, buf, CHUNK_SIZE, file_size, &fill_buf);
    parser_init(&parser, &ring_buf);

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


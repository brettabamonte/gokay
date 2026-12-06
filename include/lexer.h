#ifndef _LEXER_H
#define _LEXER_H 1

#include "ring.h"
#include "types.h"

#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(_WIN32) || defined(_WIN64)
    #include <io.h>
#else
    #include <unistd.h>
#endif


typedef struct Lexer {
    const char      *name;
    unsigned char   *buf;
    RingBuf         *ring_buf;
    int             file_size;
    int             start;
    int             pos;
} Lexer;

struct StateFn;
typedef struct StateFn (*StateHandler)(Lexer *lexer);
struct StateFn {
    StateHandler next;
};
typedef struct StateFn StateFn;


int     lexer_init(Lexer *lexer, RingBuf *ring_buf, unsigned char *buf, size_t file_size);
void    lexer_run(Lexer *lexer);

#endif

#ifndef _LEXER_H
#define _LEXER_H 1

#include "ring.h"
#include "stable.h"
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


#define UTF8_PLUS               0x2B
#define UTF8_AMPERSAND          0x26
#define UTF8_HYPHEN             0x2D
#define UTF8_EXCLAMATION        0x21
#define UTF8_LEFT_PAREN         0x28
#define UTF8_RIGHT_PAREN        0x29
#define UTF8_VERTICAL_LINE      0x7C
#define UTF8_EQUAL              0x3D
#define UTF8_LT_SIGN            0x3C
#define UTF8_GT_SIGN            0x3E
#define UTF8_LEFT_BRACKET       0x5B
#define UTF8_RIGHT_BRACKET      0x5D
#define UTF8_ASTERISK           0x2A
#define UTF8_CIRCUMFLEX         0x5E
#define UTF8_LEFT_BRACE         0x7B
#define UTF8_RIGHT_BRACE        0x7D
#define UTF8_FORWARD_SLASH      0x2F
#define UTF8_COLON              0x3A
#define UTF8_COMMA              0x2C
#define UTF8_SEMICOLON          0x3B
#define UTF8_PERCENTAGE         0x25
#define UTF8_TILDE              0x7E
#define UTF8_SPACE              0x20
#define UTF8_TAB                0x09
#define UTF8_NEWLINE            0x0A
#define UTF8_CARRIAGE_RETURN    0x0D


typedef struct Lexer {
    const char      *name;
    unsigned char   *buf;
    RingBuf         *ring_buf;
    SymbolTable     *symbol_table;
    int             file_size;
    int             start;
    int             pos;
    int             line_no;
    int             col_no;
} Lexer;

struct StateFn;
typedef struct StateFn (*StateHandler)(Lexer *lexer);
struct StateFn {
    StateHandler next;
};
typedef struct StateFn StateFn;


int     lexer_init(Lexer *lexer, RingBuf *ring_buf, SymbolTable *symbol_table, unsigned char *buf, size_t file_size);
void    lexer_run(Lexer *lexer);

#endif

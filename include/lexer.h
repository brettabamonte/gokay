#ifndef _LEXER_H
#define _LEXER_H 1

#include "ring.h"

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

#define TOKEN_CLASS_IDENTIFIER            0x01
#define TOKEN_CLASS_KEYWORD               0x02
#define TOKEN_CLASS_OPERATORS_AND_PUNC    0x03
#define TOKEN_CLASS_LITERAL               0x04

#define TOKEN_VAL_KEYWORD_BREAK         0x01
#define TOKEN_VAL_KEYWORD_DEFAULT       0x02
#define TOKEN_VAL_KEYWORD_FUNC          0x03
#define TOKEN_VAL_KEYWORD_INTERFACE     0x04
#define TOKEN_VAL_KEYWORD_SELECT        0x05
#define TOKEN_VAL_KEYWORD_CASE          0x06
#define TOKEN_VAL_KEYWORD_DEFER         0x07
#define TOKEN_VAL_KEYWORD_GO            0x08
#define TOKEN_VAL_KEYWORD_MAP           0x09
#define TOKEN_VAL_KEYWORD_STRUCT        0x0A
#define TOKEN_VAL_KEYWORD_CHAN          0x0B
#define TOKEN_VAL_KEYWORD_ELSE          0x0C
#define TOKEN_VAL_KEYWORD_GOTO          0x0D
#define TOKEN_VAL_KEYWORD_PACKAGE       0x0E
#define TOKEN_VAL_KEYWORD_SWITCH        0x0F
#define TOKEN_VAL_KEYWORD_CONST         0x10
#define TOKEN_VAL_KEYWORD_FALLTHROUGH   0x11
#define TOKEN_VAL_KEYWORD_IF            0x12
#define TOKEN_VAL_KEYWORD_RANGE         0x13
#define TOKEN_VAL_KEYWORD_TYPE          0x14
#define TOKEN_VAL_KEYWORD_CONTINUE      0x15
#define TOKEN_VAL_KEYWORD_FOR           0x16
#define TOKEN_VAL_KEYWORD_IMPORT        0x17
#define TOKEN_VAL_KEYWORD_RETURN        0x18
#define TOKEN_VAL_KEYWORD_VAR           0x19

#define TOKEN_VAL_OPERATOR_AND_PUNC_PLUS                0x2B // +
#define TOKEN_VAL_OPERATOR_AND_PUNC_AMPERSAND           0x02
#define TOKEN_VAL_OPERATOR_AND_PUNC_PLUS_ASSIGN         0x03
#define TOKEN_VAL_OPERATOR_AND_PUNC_AND_ASSIGN          0x04
#define TOKEN_VAL_OPERATOR_AND_PUNC_LOGICAL_AND         0x05
#define TOKEN_VAL_OPERATOR_AND_PUNC_EQUAL               0x06
#define TOKEN_VAL_OPERATOR_AND_PUNC_NOT_EQUAL           0x07
#define TOKEN_VAL_OPERATOR_AND_PUNC_LEFT_PAREN          0x08
#define TOKEN_VAL_OPERATOR_AND_PUNC_RIGHT_PAREN         0x09
#define TOKEN_VAL_OPERATOR_AND_PUNC_MINUS               0x0A
#define TOKEN_VAL_OPERATOR_AND_PUNC_BITWISE_OR          0x0B
#define TOKEN_VAL_OPERATOR_AND_PUNC_MINUS_ASSIGN        0x0C
#define TOKEN_VAL_OPERATOR_AND_PUNC_OR_ASSIGN           0x0D
#define TOKEN_VAL_OPERATOR_AND_PUNC_LOGICAL_OR          0x0E
#define TOKEN_VAL_OPERATOR_AND_PUNC_LESS_THAN           0x0F
#define TOKEN_VAL_OPERATOR_AND_PUNC_LESS_EQUAL          0x10
#define TOKEN_VAL_OPERATOR_AND_PUNC_LEFT_BRACKET        0x11
#define TOKEN_VAL_OPERATOR_AND_PUNC_RIGHT_BRACKET       0x12
#define TOKEN_VAL_OPERATOR_AND_PUNC_ASTERISK            0x13
#define TOKEN_VAL_OPERATOR_AND_PUNC_BITWISE_XOR         0x14
#define TOKEN_VAL_OPERATOR_AND_PUNC_MULTIPLY_ASSIGN     0x15
#define TOKEN_VAL_OPERATOR_AND_PUNC_XOR_ASSIGN          0x16
#define TOKEN_VAL_OPERATOR_AND_PUNC_LEFT_ARROW          0x17
#define TOKEN_VAL_OPERATOR_AND_PUNC_GREATER_THAN        0x18
#define TOKEN_VAL_OPERATOR_AND_PUNC_GREATER_EQUAL       0x19
#define TOKEN_VAL_OPERATOR_AND_PUNC_LEFT_BRACE          0x1A
#define TOKEN_VAL_OPERATOR_AND_PUNC_RIGHT_BRACE         0x1B
#define TOKEN_VAL_OPERATOR_AND_PUNC_SLASH               0x1C
#define TOKEN_VAL_OPERATOR_AND_PUNC_LEFT_SHIFT          0x1D
#define TOKEN_VAL_OPERATOR_AND_PUNC_DIVIDE_ASSIGN       0x1E
#define TOKEN_VAL_OPERATOR_AND_PUNC_LEFT_SHIFT_ASSIGN   0x1F
#define TOKEN_VAL_OPERATOR_AND_PUNC_INCREMENT           0x20
#define TOKEN_VAL_OPERATOR_AND_PUNC_ASSIGN              0x21
#define TOKEN_VAL_OPERATOR_AND_PUNC_DEFINE              0x22
#define TOKEN_VAL_OPERATOR_AND_PUNC_COMMA               0x23
#define TOKEN_VAL_OPERATOR_AND_PUNC_SEMICOLON           0x24
#define TOKEN_VAL_OPERATOR_AND_PUNC_MODULO              0x25
#define TOKEN_VAL_OPERATOR_AND_PUNC_RIGHT_SHIFT         0x26
#define TOKEN_VAL_OPERATOR_AND_PUNC_MODULO_ASSIGN       0x27
#define TOKEN_VAL_OPERATOR_AND_PUNC_RIGHT_SHIFT_ASSIGN  0x28
#define TOKEN_VAL_OPERATOR_AND_PUNC_DECREMENT           0x29
#define TOKEN_VAL_OPERATOR_AND_PUNC_LOGICAL_NOT         0x2A
#define TOKEN_VAL_OPERATOR_AND_PUNC_ELLIPSIS            0x2B
#define TOKEN_VAL_OPERATOR_AND_PUNC_DOT                 0x2C
#define TOKEN_VAL_OPERATOR_AND_PUNC_COLON               0x2D
#define TOKEN_VAL_OPERATOR_AND_PUNC_BIT_CLEAR           0x2E
#define TOKEN_VAL_OPERATOR_AND_PUNC_BIT_CLEAR_ASSIGN    0x2F
#define TOKEN_VAL_OPERATOR_AND_PUNC_TILDE               0x30

typedef struct Token {
    char            *filename;
    int             lineno;
    int             colstart;
    int             colend;
    unsigned char   tclass;
    unsigned char   tval;
} Token;

typedef struct Lexer {
    FILE            *fp;
    const char      *name;
    unsigned char   *buf;
    int             (*fill_buf)(void *dst, FILE *fp, int file_size, int pos);
    RingBuf         *ring_buf;
    int             max_buf_size;
    int             cur_buf_size;
    int             file_size;
    int             start;
    int             pos;
    int             width;
    int             chunk;
} Lexer;

struct StateFn;
typedef struct StateFn (*StateHandler)(Lexer *lexer);
struct StateFn {
    StateHandler next;
};
typedef struct StateFn StateFn;


int     lexer_init(Lexer *lexer, FILE *fp, RingBuf *ring_buf, unsigned char *buf, size_t max_buf_size, size_t file_size, int(*fill_buf_cb)(void *dst, FILE *fp, int file_size, int pos));
void    lexer_run(Lexer *lexer);

#endif

#ifndef _LEXER_H
#define _LEXER_H 1

#include <stddef.h>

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

#define TOKEN_VAL_OPERATOR_AND_PUNC_+       0x01
#define TOKEN_VAL_OPERATOR_AND_PUNC_&       0x02
#define TOKEN_VAL_OPERATOR_AND_PUNC_+=      0x03
#define TOKEN_VAL_OPERATOR_AND_PUNC_&=      0x04
#define TOKEN_VAL_OPERATOR_AND_PUNC_&&      0x05
#define TOKEN_VAL_OPERATOR_AND_PUNC_==      0x06
#define TOKEN_VAL_OPERATOR_AND_PUNC_!=      0x07
#define TOKEN_VAL_OPERATOR_AND_PUNC_(       0x08
#define TOKEN_VAL_OPERATOR_AND_PUNC_)       0x09
#define TOKEN_VAL_OPERATOR_AND_PUNC_-       0x0A
#define TOKEN_VAL_OPERATOR_AND_PUNC_|       0x0B
#define TOKEN_VAL_OPERATOR_AND_PUNC_-=      0x0C
#define TOKEN_VAL_OPERATOR_AND_PUNC_|=      0x0D
#define TOKEN_VAL_OPERATOR_AND_PUNC_||      0x0E
#define TOKEN_VAL_OPERATOR_AND_PUNC_<       0x0F
#define TOKEN_VAL_OPERATOR_AND_PUNC_<=      0x10
#define TOKEN_VAL_OPERATOR_AND_PUNC_[       0x11
#define TOKEN_VAL_OPERATOR_AND_PUNC_]       0x12
#define TOKEN_VAL_OPERATOR_AND_PUNC_*       0x13
#define TOKEN_VAL_OPERATOR_AND_PUNC_^       0x14
#define TOKEN_VAL_OPERATOR_AND_PUNC_*=      0x15
#define TOKEN_VAL_OPERATOR_AND_PUNC_^=      0x16
#define TOKEN_VAL_OPERATOR_AND_PUNC_<-      0x17
#define TOKEN_VAL_OPERATOR_AND_PUNC_>       0x18
#define TOKEN_VAL_OPERATOR_AND_PUNC_>=      0x19
#define TOKEN_VAL_OPERATOR_AND_PUNC_{       0x1A
#define TOKEN_VAL_OPERATOR_AND_PUNC_}       0x1B
#define TOKEN_VAL_OPERATOR_AND_PUNC_/       0x1C
#define TOKEN_VAL_OPERATOR_AND_PUNC_<<      0x1D
#define TOKEN_VAL_OPERATOR_AND_PUNC_/=      0x1E
#define TOKEN_VAL_OPERATOR_AND_PUNC_<<=     0x1F
#define TOKEN_VAL_OPERATOR_AND_PUNC_++      0x20
#define TOKEN_VAL_OPERATOR_AND_PUNC_=       0x21
#define TOKEN_VAL_OPERATOR_AND_PUNC_:=      0x22
#define TOKEN_VAL_OPERATOR_AND_PUNC_,       0x23
#define TOKEN_VAL_OPERATOR_AND_PUNC_;       0x24
#define TOKEN_VAL_OPERATOR_AND_PUNC_%       0x25
#define TOKEN_VAL_OPERATOR_AND_PUNC_>>      0x26
#define TOKEN_VAL_OPERATOR_AND_PUNC_%=      0x27
#define TOKEN_VAL_OPERATOR_AND_PUNC_>>=     0x28
#define TOKEN_VAL_OPERATOR_AND_PUNC_--      0x29
#define TOKEN_VAL_OPERATOR_AND_PUNC_!       0x2A
#define TOKEN_VAL_OPERATOR_AND_PUNC_...     0x2B
#define TOKEN_VAL_OPERATOR_AND_PUNC_.       0x2C
#define TOKEN_VAL_OPERATOR_AND_PUNC_:       0x2D
#define TOKEN_VAL_OPERATOR_AND_PUNC_&^      0x2E
#define TOKEN_VAL_OPERATOR_AND_PUNC_&^=     0x2F
#define TOKEN_VAL_OPERATOR_AND_PUNC_~       0x30

typedef struct Lexer Lexer;

typedef struct Token {
    char            *filename;
    int             lineno;
    int             colstart;
    int             colend;
    unsigned char   tclass;
    unsigned char   tval;
} Token;

/* 
 *
 * create
 * provide stream
 * get token returned and client has to call it
 * get token by providing buffer for lexer to emit tokens to
 *
 */

Lexer*  lexer_new(void);
void    lexer_emit_token(Lexer *lexer, Token *dst);
void    lexer_emit_tokens(Lexer *lexer, Token **dst, size_t dst_size);

#endif

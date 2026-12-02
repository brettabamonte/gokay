/*
 * inspo: https://go.dev/talks/2011/lex.slide
 */

#include <stdlib.h>
#include "lexer.h"

static const char* KEYWORDS[] = {
    "break", "default",  "func", "interface", "select",
    "case", "defer", "go", "map", "struct", "chan", "else",
    "goto", "package", "switch", "const", "fallthrough",
    "if", "range", "type", "continue", "for", "import",
    "return", "var"
};

static const char *OPERATORS_AND_PUNC[] = {
    "+", "&", "+=", "&=", "&&", "==", "!=", "(", ")",
    "-", "|", "-=", "|=", "||", "<" , "<=", "[", "]",
    "*", "^", "*=", "^=", "<-", ">" , ">=", "{", "}",
    "/", "<<", "/=","<<=", "++", "=", ":=", ",", ";",
    "%", ">>", "%=",">>=", "--", "!", "...", ".", ":",
    "&^", "&^=", "~"
};

typedef struct Lexer {
    const char      *name;
    unsigned char   *buf;
    int             buf_size;
    int             start;
    int             pos;
    int             width;
    void**          items; //TODO: strongly type this array
} Lexer;


static StateFnPtr* lex_text(Lexer *lexer);


/* public api */

Lexer* lexer_new(void)
{
    Lexer *res;
    res = (Lexer *)malloc(sizeof(*res));
    if (res == NULL)
        return NULL;

    memset(res, '\0', sizeof(*res));
    return res;
}

void lexer_run(Lexer *lexer, unsigned char *buf, size_t n)
{
    StateFn state;
    StateFnPtr *fn_ptr;

    //lexer->name = ?;
    lexer->buf = buf;
    lexer->buf_size = n;
    lexer->start = 0;
    lexer->pos = 0;
    //lexer->width = ?;
    //lexer->items = ?;

    for(state = &lex_text; state != NULL;)
    {
        if ((fn_ptr = state(lexer)) == NULL)
            return;
        state = fn_ptr->ptr;
    }
    return;
}

/* internal lexer functions */
//TODO: instead of int have token type or preprocessor directive
int lexer_next(Lexer *lexer)
{
    if (lexer->pos + 1 >= lexer->buf_size)
        return -1;
    return (int)lexer->buf[lexer->pos+1];
}

void lexer_emit(Lexer *lexer)
{
    return;
}

/* internal state functions */

static StateFnPtr* lex_text(Lexer *lexer)
{
    if (lexer_next(lexer) == "p")
    {
        printf("p");
        return &lex_text;
    }
    return NULL;
}



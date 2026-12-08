/*
 * inspo: https://go.dev/talks/2011/lex.slide
 */

#include "lexer.h"


#define NEWLINE(lexer) \
    do {\
        lexer->line_no++;\
        lexer->col_no = 1;\
    } while(0)

/* helper lexer functions */
static StateFn lex_text(Lexer *lexer);
static StateFn lex_comment(Lexer *lexer);
static StateFn lex_whitespace(Lexer *lexer);


/* random helper functions */
static int is_whitespace(int ch);

/* public api */

int lexer_init(Lexer *lexer, RingBuf *ring_buf, SymbolTable *symbol_table, unsigned char *buf, size_t file_size)
{
    assert(lexer);
    assert(ring_buf);
    assert(symbol_table);

    //lexer->name = ?;
    lexer->buf = buf;
    lexer->ring_buf = ring_buf;
    lexer->symbol_table = symbol_table;
    lexer->file_size = file_size;
    lexer->start = 0;
    lexer->pos = 0;
    lexer->line_no = 1;
    lexer->col_no = 1;

    return 0;
}

void lexer_run(Lexer *lexer, unsigned char *buf, size_t n)
{
    StateFn state = { lex_text };
    while (state.next != NULL)
        state = state.next(lexer);
    return;
}

//TODO: instead of int have token type or preprocessor directive
static int lexer_next(Lexer *lexer)
{
    if (lexer->pos + 1 >= lexer->file_size)
        return -1;
    return (int) lexer->buf[lexer->pos + 1];
}

static int lexer_peek(Lexer *lexer, int n)
{
    if (lexer->pos + n >= lexer->file_size)
        return -1;

    return (int) lexer->buf[lexer->pos + n];
}

static int lexer_current(Lexer *lexer)
{
    return (int) lexer->buf[lexer->pos];
}

static void lexer_emit(Lexer *lexer, TokenClass tclass)
{
    //TODO: what to do if it's a noop?
    Token token;
    if (tclass == TOKEN_CLASS_EOF)
    {
        token = (Token) { NULL, 0, tclass };
        ringbuf_add(lexer->ring_buf, token);
    }
    else if (lexer->pos > lexer->start)
    {
        token = (Token) { &lexer->buf[lexer->start], lexer->pos - lexer->start, tclass };
        ringbuf_add(lexer->ring_buf, token);
        lexer->start = lexer->pos;
    }
    return;
}

static int lexer_skip_until(Lexer *lexer, int target)
{
    int cur;
    cur = lexer_current(lexer);
    for(; cur != target && cur != -1; cur = lexer_current(lexer))
        lexer->start = ++lexer->pos;
    return cur == target ? 0 : cur;
}

static void lexer_ignore(Lexer *lexer)
{
    lexer->start = lexer->pos;
}

static void lexer_advance(Lexer *lexer)
{
    lexer->pos++;
    lexer->col_no++;
    return;
}
static void lexer_advance_by(Lexer *lexer, int n)
{
    lexer->pos += n;
    lexer->col_no += n;
    return;
}

static int lexer_previous(Lexer *lexer)
{
    if (lexer->pos == 0)
        return -1;
    return (int) lexer->buf[lexer->pos - 1];
}

/* internal state functions */

static StateFn lex_text(Lexer *lexer)
{
    int curr;
    curr = lexer_current(lexer);
    switch (curr)
    {
        case 0:
        case -1:
        {
            lexer_emit(lexer, TOKEN_CLASS_EOF);
            return (StateFn) { NULL };
        } break;
        case UTF8_SPACE:
        case UTF8_TAB:
        case UTF8_NEWLINE:
        {
            NEWLINE(lexer);
        }
        case UTF8_CARRIAGE_RETURN:
        {
            return (StateFn) { lex_whitespace };
        } break;
        case UTF8_FORWARD_SLASH:
        {
            int next = lexer_next(lexer);
            switch (next)
            {
                case 0x2A:
                case 0x2F:
                {
                    lexer_advance(lexer);
                    return (StateFn) { lex_comment };
                } break;
            }
        } break;
        case UTF8_PLUS:
        {
            int next = lexer_next(lexer);

            switch(next)
            {
                case 
            }
            lexer_advance(lexer);
            lexer_emit(lexer, TOKEN_CLASS_OPERATORS_AND_PUNC);
            return (StateFn) { lex_text };
        } break;
        case UTF8_AMPERSAND:
        {
            int next = lexer_next(lexer);

            if (is_whitespace(next))
            {
                lexer_advance(lexer);
                lexer_emit(lexer, TOKEN_CLASS_OPERATORS_AND_PUNC);
            }
            else if (next == UTF8_EQUAL)
            {
                next = lexer_peek(lexer, 2);
                switch (next)
                {
                    case UTF8_SPACE:
                    case UTF8_TAB:
                    case UTF8_NEWLINE:
                    {
                        NEWLINE(lexer);
                    }
                    case UTF8_CARRIAGE_RETURN:
                    {
                        lexer_advance_by(lexer, 2);
                        lexer_emit(lexer, TOKEN_CLASS_OPERATORS_AND_PUNC);
                    } break;
                    case UTF8_AMPERSAND:
                    {
                        lexer_advance_by(lexer, 2);
                        lexer_emit(lexer, TOKEN_CLASS_OPERATORS_AND_PUNC);
                    } break;
                }
            }
            }
            else if (next == UTF
            lexer_advance(lexer);
            lexer_emit(lexer, TOKEN_CLASS_OPERATORS_AND_PUNC);
            return (StateFn) { lex_text };
        } break;
    }
    lexer_advance(lexer);
    lexer_emit(lexer, TOKEN_CLASS_LITERAL);
    return (StateFn) { lex_text };
}

static StateFn lex_comment(Lexer *lexer)
{
    int curr;
    curr = lexer_current(lexer);
    switch (curr)
    {
        case UTF8_ASTERISK:
        {
            while (1)
            {
                if ((lexer_skip_until(lexer, UTF8_ASTERISK)) != 0)
                    return (StateFn) { NULL }; //TODO: emit useful error messaging when running into linting issue
                if ((lexer_next(lexer)) == UTF8_FORWARD_SLASH)
                {
                    lexer_advance(lexer);
                    lexer_advance(lexer);
                    lexer_ignore(lexer);
                    return (StateFn) { lex_text };
                }
                else
                {
                    lexer_advance(lexer);
                    lexer_ignore(lexer);
                }
            }

        } break;
        case UTF8_FORWARD_SLASH:
        {
            if((lexer_skip_until(lexer, UTF8_NEWLINE)) == -1)
                return (StateFn) { NULL }; //TODO: emit useful error messaging when running into linting issue
            lexer_advance(lexer);
            lexer_ignore(lexer);
            return (StateFn) { lex_text };
        } break;
        default:
        {
            return (StateFn) { NULL }; //TODO: emit useful error messaging when running into linting issue
        }
    }
}

static StateFn lex_whitespace(Lexer *lexer)
{
    int next;

    while (1)
    {
        next = lexer_next(lexer);
        switch (next)
        {
            case UTF8_SPACE:
            case UTF8_TAB:
            case UTF8_NEWLINE:
            {
                NEWLINE(lexer);
            }
            case UTF8_CARRIAGE_RETURN:
            {
                lexer_advance(lexer);
                lexer_ignore(lexer);
            } break;
            default:
            {
                lexer_advance(lexer);
                lexer_ignore(lexer);
                return (StateFn) { lex_text };
            };
        }
    }
}

/* random helper functions */

static int is_whitespace(int ch)
{
    if (ch == UTF8_SPACE || ch == UTF8_TAB || ch == UTF8_NEWLINE || ch == UTF8_CARRIAGE_RETURN)
        return 1;
    return 0;
}

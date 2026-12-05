/*
 * inspo: https://go.dev/talks/2011/lex.slide
 */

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

static StateFn lex_text(Lexer *lexer);
static StateFn lex_comment(Lexer *lexer);
static StateFn lex_whitespace(Lexer *lexer);

/* public api */

int lexer_init(Lexer *lexer, FILE *fp, RingBuf *ring_buf, unsigned char *buf, size_t max_buf_size, size_t file_size, int(*fill_buf_cb)(void *dst, FILE *fp, int file_size, int pos))
{
    assert(fill_buf_cb);

    lexer->fp = fp;
    //lexer->name = ?;
    lexer->buf = buf;
    lexer->fill_buf = fill_buf_cb;
    lexer->ring_buf = ring_buf;
    lexer->max_buf_size = max_buf_size;
    lexer->file_size = file_size;
    lexer->start = 0;
    lexer->pos = 0;
    lexer->chunk = 0;

    if ((lexer->cur_buf_size = fill_buf_cb(buf, fp, file_size, 0)) < 1)
        return -1; //TODO: better error handling

    return 0;
}

void lexer_run(Lexer *lexer, unsigned char *buf, size_t n)
{
    StateFn state = { lex_text };
    while (state.next != NULL)
        state = state.next(lexer);
    return;
}

/* internal lexer functions */
static inline int should_fill_buf(Lexer *lexer)
{
    if (lexer->pos == ((lexer->chunk * lexer->max_buf_size) + lexer->cur_buf_size))
    {
        lexer->chunk++;
        return 1;
    }
    else
        return 0;
}

//TODO: instead of int have token type or preprocessor directive
static int lexer_next(Lexer *lexer)
{
    int pos_offset = (lexer->pos - (lexer->max_buf_size * lexer->chunk));
    if (pos_offset + 1 >= lexer->cur_buf_size)
        return -1; //TODO: better err handling
    return lexer->buf[pos_offset + 1];
}

static int lexer_current(Lexer *lexer)
{
    int fill_buf_res;
    if (should_fill_buf(lexer))
    {
        if((fill_buf_res = lexer->fill_buf(lexer->buf, lexer->fp, lexer->file_size, lexer->pos)) == -1)
            return -1; //TODO: better err handling
        else if (fill_buf_res == 0)
            return -1; //TODO: better err handling / signal to client that eof reached
    }
    return lexer->buf[((lexer->chunk) ? (lexer->pos - (lexer->max_buf_size * lexer->chunk)) : lexer->pos)];
}

static void lexer_emit(Lexer *lexer, TokenClass tclass)
{
    //TODO: what to do if it's a noop?
    Token token;
    if (tclass == TOKEN_CLASS_EOF)
    {
        token = (Token) { NULL, 0, tclass };
        ringbuf_add(lexer->ring_buf, (void*)&token);
    }
    else if (lexer->pos > lexer->start)
    {
        token = (Token) { &lexer->buf[((lexer->chunk) ? (lexer->start - (lexer->max_buf_size * lexer->chunk)) : lexer->start)], lexer->pos - lexer->start, tclass };
        ringbuf_add(lexer->ring_buf, (void*)&token);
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
    return;
}

static int lexer_previous(Lexer *lexer)
{
    if ((lexer->pos - (lexer->max_buf_size * lexer->chunk)) == 0)
        return -1;
    return lexer->buf[((lexer->chunk) ? ((lexer->pos - 1) - (lexer->max_buf_size * lexer->chunk)) : lexer->pos - 1)];
}

/* internal state functions */

static StateFn lex_text(Lexer *lexer)
{
    int tmp;
    tmp = lexer_current(lexer);
    switch (tmp)
    {
        case 0:
        case -1:
        {
            lexer_emit(lexer, TOKEN_CLASS_EOF);
            return (StateFn) { NULL };
        } break;
        case 0x20: // space
        case 0x09: // tab
        case 0x0A: // newline
        case 0x0D: // carriage return
        {
            return (StateFn) { lex_whitespace };
        } break;
        case 0x2F: // '/'
        {
            return (StateFn) { lex_comment };
        } break;
        case TOKEN_VAL_OPERATOR_AND_PUNC_PLUS:
        {
            lexer_advance(lexer);
            lexer_emit(lexer, TOKEN_CLASS_OPERATORS_AND_PUNC);
            return (StateFn) { lex_text };
        } break;
        default:
        {
            lexer_advance(lexer);
            lexer_emit(lexer, TOKEN_CLASS_LITERAL);
            return (StateFn) { lex_text };
        }
    }
}

static StateFn lex_comment(Lexer *lexer)
{
    int next;
    next = lexer_next(lexer);
    switch (next)
    {
        case 0x2A:
        {
            while (1)
            {
                if ((lexer_skip_until(lexer, 0x2A)) != 0)
                    return (StateFn) { NULL }; //TODO: emit useful error messaging when running into linting issue
                if ((lexer_next(lexer)) == 0x2F)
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
        case 0x2F:
        {
            if((lexer_skip_until(lexer, 0x0A)) == -1)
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
            case 0x20: // space
            case 0x09: // tab
            case 0x0A: // newline
            case 0x0D: // carriage return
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



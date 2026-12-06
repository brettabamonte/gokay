
#include "parser.h"


void parser_init(Parser *parser, RingBuf *ring_buf)
{
    assert(parser);
    assert(ring_buf);

    parser->ring_buf = ring_buf;

    return;
}

int parser_run(Parser *parser)
{
    Token tok;
    while (1)
    {
        tok = ringbuf_get(parser->ring_buf);

        switch (tok.tclass)
        {
            case TOKEN_CLASS_EOF:
            {
                return 1;
            } break;
            default:
            {
                write(1, tok.start, tok.len);
            };
        }
    }
}

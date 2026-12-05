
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
    Token curr;
    while (1)
    {
        curr = (*(Token *) ringbuf_get(parser->ring_buf));

        switch (curr.tclass)
        {
            case TOKEN_CLASS_EOF:
            {
                return 1;
            } break;
            default:
            {
                write(1, curr.start, curr.len);
            };
        }
    }
}

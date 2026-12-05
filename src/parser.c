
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

    return 0;
}

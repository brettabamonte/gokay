#ifndef _PARSER_H
#define _PARSER_H 1

#include "ring.h"
#include "types.h"

#include <assert.h>
#include <stdio.h>

typedef struct Parser {
    RingBuf *ring_buf;
} Parser;

void parser_init(Parser *parser, RingBuf *ring_buf);
int parser_run(Parser *parser);

#endif

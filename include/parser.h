#ifndef _PARSER_H
#define _PARSER_H 1

#include "ring.h"
#include "stable.h"
#include "types.h"

#include <assert.h>
#include <stdio.h>

typedef struct Parser {
    RingBuf     *ring_buf;
    SymbolTable *symbol_table;
} Parser;

void parser_init(Parser *parser, RingBuf *ring_buf, SymbolTable *symbol_table);
int parser_run(Parser *parser);

#endif

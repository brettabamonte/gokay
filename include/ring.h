#ifndef _RING_H
#define _RING_H 1

#include "types.h"

#include <assert.h>
#include <string.h>

typedef struct RingBuf {
    void *items;
    int  item_size;
    int  len;
    int  r_idx;
    int  w_idx;
} RingBuf;


//NOTE: implementation atm expects at most 1 producer & 1 consumer.

void ringbuf_init(RingBuf *ringbuf, void *items, int len, int item_size);
void *ringbuf_get(RingBuf *ringbuf);
int ringbuf_add(RingBuf *ringbuf, void *item);

#endif


#include "ring.h"

void ringbuf_init(RingBuf *ringbuf, void *items, int len, int item_size)
{
    assert(ringbuf);
    assert(len > 0);
    assert(item_size > 0);

    ringbuf->items = items;
    ringbuf->len = len;
    ringbuf->item_size = item_size;
    ringbuf->r_idx = ringbuf->w_idx = 0;

    return;
}

void *ringbuf_get(RingBuf *ringbuf)
{
    void *res;
    volatile int *r_idx = &ringbuf->r_idx;
    volatile int *w_idx = &ringbuf->w_idx;
    volatile int offset = ringbuf->item_size * *r_idx;

    //TODO: spin loop is fine for now. look to use compiler intrinsics like _mm_sleep for x86/x64
    while (*r_idx == *w_idx)
        ;

    res = (u8 *)ringbuf->items + offset;
    ringbuf->r_idx = (*r_idx + 1) % ringbuf->len;

    return res;
}

int ringbuf_add(RingBuf *ringbuf, void *item)
{
    volatile int *r_idx = &ringbuf->r_idx;
    volatile int *w_idx = &ringbuf->w_idx;

    volatile int target_w_idx = (*w_idx + 1) % ringbuf->len;

    ////TODO: not sure we should use spin loop here. maybe instead return err value to client to have them handle
    //while(*w_idx == *r_idx && *w_idx == 0)
    //    ;

    memcpy((u8 *)ringbuf->items + (ringbuf->item_size * *w_idx), item, ringbuf->item_size);
    ringbuf->w_idx = target_w_idx;

    return 1;
}

#ifndef _RING_H
#define _RING_H 1

#include "types.h"
#include "utils.h"

#include <assert.h>
#include <string.h>


#ifdef WIN
    #include <synchapi.h>
#elif POSIX
    #include <pthread.h>
#endif

typedef struct RingBuf {
    #if WIN
    CRITICAL_SECTION    buf_lock;
    CONDITION_VARIABLE  buf_not_empty;
    CONDITION_VARIABLE  buf_not_full;
    #elif POSIX
    pthread_mutex_t     count_lock;
    #endif
    Token               *tokens;
    int                 len;
    int                 ridx;
    int                 widx;
    int                 count;
} RingBuf;


void    ringbuf_init(RingBuf *ringbuf, Token *items, int len);
Token   ringbuf_get(RingBuf *ringbuf);
void    ringbuf_add(RingBuf *ringbuf, Token token);

#endif

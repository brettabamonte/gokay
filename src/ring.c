
#include "ring.h"

/* public api */

void ringbuf_init(RingBuf *ringbuf, Token *tokens, int len)
{
    assert(ringbuf);
    assert(len > 0);

    ringbuf->tokens = tokens;
    ringbuf->len = len;
    ringbuf->ridx = ringbuf->widx = 0;

    #ifdef WIN
    InitializeCriticalSection(&ringbuf->buf_lock);
    InitializeConditionVariable(&ringbuf->buf_not_empty);
    InitializeConditionVariable(&ringbuf->buf_not_full);

    #elif POSIX
    assert(0); //TODO not implemented
    #endif

    return;
}

Token ringbuf_get(RingBuf *ringbuf)
{
    Token res;

    #if WIN
    EnterCriticalSection(&ringbuf->buf_lock);

    while(ringbuf->count == 0)
        SleepConditionVariableCS(&ringbuf->buf_not_empty, &ringbuf->buf_lock, INFINITE);

    res = ringbuf->tokens[ringbuf->ridx];
    ringbuf->ridx = (ringbuf->ridx + 1) % ringbuf->len;
    ringbuf->count--;

    WakeConditionVariable(&ringbuf->buf_not_full);
    LeaveCriticalSection(&ringbuf->buf_lock);

    return res;
    #endif
}

void ringbuf_add(RingBuf *ringbuf, Token token)
{
    #if WIN
    EnterCriticalSection(&ringbuf->buf_lock);

    while(ringbuf->count == ringbuf->len)
        SleepConditionVariableCS(&ringbuf->buf_not_full, &ringbuf->buf_lock, INFINITE);

    ringbuf->tokens[ringbuf->widx] = token;
    ringbuf->widx = (ringbuf->widx + 1) % ringbuf->len;
    ringbuf->count++;

    WakeConditionVariable(&ringbuf->buf_not_empty);
    LeaveCriticalSection(&ringbuf->buf_lock);

    return;
    #endif
}

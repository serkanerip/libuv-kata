#ifndef TIMER_UTILS_H
#define TIMER_UTILS_H

#include <uv.h>

typedef struct {
    uv_timer_t timer;
    uv_timer_cb user_cb;
} timer_ctx_t;

// Function declarations
void create_timer(uv_loop_t* loop, uint64_t timeout, uv_timer_cb cb);

#endif

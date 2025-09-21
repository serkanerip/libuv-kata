#include "timer_utils.h"
#include <stdlib.h>

void close_cb(uv_handle_t* handle) {
    free(handle);
}

void timer_cb(uv_timer_t* handle) {
    timer_ctx_t* ctx = handle->data;
    ctx->user_cb(handle);
    uv_timer_stop(handle);
    uv_close((uv_handle_t*) handle, close_cb);
}

void create_timer(uv_loop_t* loop, uint64_t timeout, uv_timer_cb cb) {
    timer_ctx_t* ctx = (timer_ctx_t*) malloc(sizeof(timer_ctx_t));
    ctx->user_cb = cb;
    uv_timer_init(loop, &ctx->timer);
    ctx->timer.data = ctx;
    uv_timer_start(&ctx->timer, timer_cb, timeout, 0); // No repeat
}

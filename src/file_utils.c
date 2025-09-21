#include "file_utils.h"
#include <stdlib.h>
#include <fcntl.h>

void file_close_cb(uv_fs_t* req) {
    file_ctx_t* ctx = req->data;
    ctx->read_cb(ctx->buf.base, ctx->size);
    uv_fs_req_cleanup(&ctx->open_req);
    uv_fs_req_cleanup(&ctx->read_req);
    uv_fs_req_cleanup(req);
    free(ctx->buf.base);
    free(ctx);
}

void fs_read_cb(uv_fs_t* req) {
    file_ctx_t* ctx = req->data;
    if (req->result < 0) {
        ctx->size = req->result;
        uv_fs_close(ctx->loop, &ctx->close_req, ctx->fd, file_close_cb);
        return;
    }
    ctx->size = req->result;
    uv_fs_close(ctx->loop, &ctx->close_req, ctx->fd, file_close_cb);
}

void file_open_cb(uv_fs_t* req) {
    file_ctx_t* ctx = req->data;
    ctx->fd = req->result;
    ctx->open_cb(ctx);
}

void fs_close_cb(uv_fs_t* req) {
    file_ctx_t* ctx = req->data;
    uv_fs_req_cleanup(req);
    free(ctx);
}

void create_file_handle(uv_loop_t* loop, const char* path, void (*cb)(void*)) {
    file_ctx_t* ctx = malloc(sizeof(file_ctx_t));
    ctx->loop = loop;
    ctx->open_cb = cb;
    ctx->open_req.data = ctx;
    uv_fs_open(loop, &ctx->open_req, path, O_RDONLY, 0, file_open_cb);
}

void read_file(void* handle, void (*cb)(const char*, ssize_t)) {
    file_ctx_t* ctx = handle;
    if (ctx->fd < 0) {
        cb(NULL, ctx->fd);
        free(ctx);
        return;
    }
    ctx->read_cb = cb;
    ctx->buf = uv_buf_init(malloc(4096), 4096);
    ctx->read_req.data = ctx;
    ctx->close_req.data = ctx;
    uv_fs_read(ctx->loop, &ctx->read_req, ctx->fd, &ctx->buf, 1, 0, fs_read_cb);
}

void close_file_handle(void* handle) {
    file_ctx_t* ctx = handle;
    uv_fs_close(ctx->loop, &ctx->close_req, ctx->fd, fs_close_cb);
}

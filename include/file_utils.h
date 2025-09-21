#ifndef FILE_UTILS_H
#define FILE_UTILS_H

#include <uv.h>

typedef struct {
    uv_fs_t open_req;
    uv_fs_t read_req;
    uv_fs_t close_req;
    int fd;
    uv_loop_t* loop;
    void (*open_cb)(void*); // callback when file is opened
    void (*read_cb)(const char*, ssize_t);
    uv_buf_t buf;
    ssize_t size;
} file_ctx_t;

// Function declarations
void create_file_handle(uv_loop_t* loop, const char* path, void (*cb)(void*));
void read_file(void* handle, void (*cb)(const char*, ssize_t));
void close_file_handle(void* handle);

#endif

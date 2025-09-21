#include <stdio.h>
#include <uv.h>
#include <stdlib.h>
#include "file_utils.h"
#include "timer_utils.h"

void my_timer_cb(uv_timer_t* handle) {
    printf("Timer fired!\n");
}

void read_file_cb(const char* data, ssize_t len) {
    if (len < 0) {
        printf("Error reading file: %s\n", uv_strerror(len));
    } else {
        printf("File content (%zd bytes):\n%s\n", len, data);
    }
}

void file_opened_cb(void* handle) {
  printf("File opened!\n");
}

int main() {
    uv_loop_t *loop = uv_default_loop();

    create_timer(loop, 2000, my_timer_cb);
    create_timer(loop, 4000, my_timer_cb);
    create_file_handle(loop, "Makefile", file_opened_cb);

    printf("Running libuv event loop...\n");
    uv_run(loop, UV_RUN_DEFAULT);

    uv_loop_close(loop);

    return 0;
}

CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -Iinclude `pkg-config --cflags libuv`
LDFLAGS = `pkg-config --libs libuv`
TARGET = main
SRC = src/main.c src/file_utils.c src/timer_utils.c

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC) $(LDFLAGS)

clean:
	rm -f $(TARGET)

.PHONY: clean

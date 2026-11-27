CC = gcc

DEBUG = -g -O0

CFLAGS = -std=c99 -I./thirdparty/raylib-6.2/src/ -Wall -Wextra -Wpedantic
LDFLAGS = -L./thirdparty/raylib-6.2/src/ -l:libraylib.a -lm -lX11

build/red:
	make -C thirdparty/raylib-6.2/src
	mkdir -p build
	$(CC) -o build/red src/* $(CFLAGS) $(LDFLAGS) $(DEBUG)

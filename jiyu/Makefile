CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic -O2 -I..
SRC = main.c search.c draw.c text.c ../queue.c ../stack.c

# WSLでパッケージをローカルに展開した場合
ifneq ($(wildcard .deps/lib/libglut.so.3.12),)
CFLAGS += -I.deps/include -I.deps/include/freetype2
LIBS = -L.deps/lib -Wl,-rpath,'$$ORIGIN/.deps/lib' -l:libglut.so.3.12 -l:libGL.so.1 -l:libfreetype.so.6 -lm
else
CFLAGS += -I/usr/include/freetype2
LIBS = -lglut -lGL -lfreetype -lm
endif

graph: $(SRC) graph.h ../stack.h ../queue.h
	$(CC) $(CFLAGS) $(SRC) -o graph $(LIBS)

.PHONY: run local
run: graph
	./graph

# Ubuntu 24.04 の WSL 用。開発用ファイルをこのフォルダ内に置く。
local:
	mkdir -p .deps/lib
	cd .deps && apt-get download libgl-dev libglu1-mesa-dev libglut-dev libglut3.12 libfreetype-dev
	cd .deps && for f in *.deb; do dpkg-deb -x "$$f" . || exit 1; done
	cp -r .deps/usr/include .deps/
	cp -L .deps/usr/lib/*/libglut.so.3.12 .deps/lib/
	$(MAKE) -B graph

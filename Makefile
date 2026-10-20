CC := cc
CCFLAGS := -Wall -ggdb

.PHONY: all clean

all: run

build/todo: src/todo.c
	@mkdir -p build
	$(CC) $(CCFLAGS) src/todo.c -o build/todo $(LDFLAGS)

run: build/todo
	./build/todo

clean:
	rm ./build/todo

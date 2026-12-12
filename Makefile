CC := cc
CCFLAGS := -Wall -ggdb

.PHONY: all clean

all: run

todo: src/todo.c
	@mkdir -p build
	$(CC) $(CCFLAGS) src/todo.c -o todo $(LDFLAGS)

run: todo
	@./todo

clean:
	rm ./todo

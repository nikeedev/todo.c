CC := cc
CCFLAGS := -D_POSIX_C_SOURCE=200809L -Wall -Wextra -ggdb -std=c11 
LDFLAGS := -lc $(shell pkg-config --libs sqlite3) 

SRCS := $(wildcard src/*.c)

.PHONY: all clean

all: run

todo: $(SRCS)
	@mkdir -p build
	$(CC) $(CCFLAGS) $(SRCS) -o todo $(LDFLAGS)

run: todo
	@./todo

clean:
	rm ./todo

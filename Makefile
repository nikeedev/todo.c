CC := cc
CCFLAGS := -Wall -ggdb
LDFLAGS := $(shell pkg-config --libs sqlite3)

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

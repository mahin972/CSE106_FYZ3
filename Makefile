# Build the test program:  make      Run all tests:  make run      Clean:  make clean
CC     = gcc
CFLAGS = -Wall -Wextra
SRC    = src/main.c src/numberTheory.c src/graphTheory.c

all: project

project: $(SRC) src/numberTheory.h src/graphTheory.h
	$(CC) $(CFLAGS) -Isrc -o project $(SRC)

run: project
	./project

clean:
	rm -f project

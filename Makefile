CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -g

SRC = main.c utils.c graph.c edge.c priority.c heap.c
HDR = utils.h graph.h edge.h priority.h heap.h

all: road_prioritizer

road_prioritizer: $(SRC)
	$(CC) $(CFLAGS) -o $@ $(SRC)

clean:
	rm -f road_prioritizer

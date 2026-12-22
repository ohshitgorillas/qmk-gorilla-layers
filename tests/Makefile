CC     ?= cc
CFLAGS += -Wall -Wextra -Wno-unused-parameter -std=c99 -I.

test: test_gorilla_layers
	./test_gorilla_layers

test_gorilla_layers: test_gorilla_layers.c ../gorilla_layers.c ../gorilla_layers.h quantum.h
	$(CC) $(CFLAGS) -o $@ test_gorilla_layers.c ../gorilla_layers.c

clean:
	rm -f test_gorilla_layers

.PHONY: test clean

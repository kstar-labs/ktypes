# ktypes - shared freestanding type definitions for the k* libraries.
#
#   make test   build and run the header smoke test
#   make clean

CC := $(if $(CC),$(CC),gcc)
BUILD_DIR := build
TEST := $(BUILD_DIR)/test-ktypes

WARNFLAGS := -std=gnu11 -Wall -Wextra -Werror -Wpedantic
TEST_CFLAGS := -O2 -g -ffreestanding -nostdinc -Iinclude $(WARNFLAGS)

.PHONY: all test clean

all: test

$(TEST): tests/test_ktypes.c include/ktypes.h Makefile
	@mkdir -p $(dir $@)
	$(CC) $(TEST_CFLAGS) -o $@ tests/test_ktypes.c

test: $(TEST)
	./$(TEST)

clean:
	rm -rf $(BUILD_DIR)

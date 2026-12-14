# --- Configuration -------------------------------------
BUILD_DIR  := build
TEST_DIR   := test

CC       ?= gcc
CPPFLAGS := -I.
CFLAGS   := -std=gnu99 -pedantic -D_GNU_SOURCE
CFLAGS   += -Wall -Wextra -Wuninitialized -Wmaybe-uninitialized
LDFLAGS  := -lm

ifdef DEBUG
CFLAGS  += -g -Og -fsanitize=undefined -fno-omit-frame-pointer
LDFLAGS += -fsanitize=undefined
else
CFLAGS  += -O2 -DRELEASE
endif

ifdef ASAN
CFLAGS  += -fsanitize=address
LDFLAGS += -fsanitize=address
endif

ifdef TSAN
CFLAGS  += -fsanitize=thread
LDFLAGS += -fsanitize=thread
endif

CPPFLAGS += -DSTX_STR_IMPLEMENTATION
CPPFLAGS += -DSTX_HMAP_IMPLEMENTATION
CPPFLAGS += -DSTX_DA_IMPLEMENTATION
CPPFLAGS += -DSTX_HASHMAP_IMPLEMENTATION

.PHONY: all debug sanitized clean compdb test

# --- Top-level targets ---------------------------------
all: test/main

test: test/main
	./test/main
	rm -f test/main

debug:
	$(MAKE) DEBUG=1 all

asan:
	$(MAKE) DEBUG=1 ASAN=1 all

tsan:
	$(MAKE) DEBUG=1 TSAN=1 all

# --- Link rules ----------------------------------------
test/main: $(BUILD_DIR)/main.o
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

# --- Compile rule (single pattern rule for every dir) --
$(BUILD_DIR)/main.o: test/main.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(CPPFLAGS) -MMD -MP -c $< -o $@

# --- Housekeeping --------------------------------------
clean:
	rm -rf $(BUILD_DIR) test/main

compdb:
	bear -- $(MAKE)

-include $(BUILD_DIR)/main.d

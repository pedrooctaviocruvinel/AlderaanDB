CFLAGS ?= -O2 -g -Wall -Wextra -Wpedantic
BUILD  := build
BIN    := $(BUILD)/alderaandb

SRCS := $(wildcard src/*.c)
OBJS := $(SRCS:src/%.c=$(BUILD)/%.o)

TESTS     := $(patsubst tests/%.c,$(BUILD)/%,$(wildcard tests/*_test.c))
TEST_SRCS := $(filter-out src/main.c,$(SRCS))

all: $(BIN)

$(BIN): $(OBJS)
	$(CC) $(CFLAGS) $(LDFLAGS) $^ -o $@

$(BUILD)/%.o: src/%.c | $(BUILD)
	$(CC) -std=c11 -Iinclude $(CFLAGS) -MMD -MP -c $< -o $@

$(BUILD):
	mkdir -p $@

run: $(BIN)
	./$(BIN)

$(BUILD)/%_test: tests/%_test.c $(TEST_SRCS) $(wildcard include/*.h) | $(BUILD)
	$(CC) -std=c11 -Iinclude $(CFLAGS) -fsanitize=address,undefined $(filter %.c,$^) -o $@

test: $(TESTS)
	@status=0; for test in $(TESTS); do echo "== $$test"; $$test || status=1; done; exit $$status

clean:
	rm -rf $(BUILD)

-include $(OBJS:.o=.d)

.PHONY: all run test clean

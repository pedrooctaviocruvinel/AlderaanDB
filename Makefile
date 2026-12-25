CFLAGS ?= -O2 -g -Wall -Wextra -Wpedantic
BUILD  := build
BIN    := $(BUILD)/alderaandb

SRCS := $(wildcard src/*.c)
OBJS := $(SRCS:src/%.c=$(BUILD)/%.o)

all: $(BIN)

$(BIN): $(OBJS)
	$(CC) $(CFLAGS) $(LDFLAGS) $^ -o $@

$(BUILD)/%.o: src/%.c | $(BUILD)
	$(CC) -std=c11 -Iinclude $(CFLAGS) -MMD -MP -c $< -o $@

$(BUILD):
	mkdir -p $@

run: $(BIN)
	./$(BIN)

clean:
	rm -rf $(BUILD)

-include $(OBJS:.o=.d)

.PHONY: all run clean

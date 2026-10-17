CC ?= gcc
CFLAGS ?= -std=c11 -Wall -Wextra -pedantic -Iinclude
BUILD = build
SRC = src/model.c src/environment.c src/probe.c src/planner.c src/agents.c src/metrics.c src/csv_writer.c

.PHONY: all test clean
all: $(BUILD)/owdl_v0

$(BUILD)/owdl_v0: $(SRC) src/main.c | $(BUILD)
	$(CC) $(CFLAGS) $(SRC) src/main.c -o $@

$(BUILD)/test_v0: $(SRC) tests/test_main.c | $(BUILD)
	$(CC) $(CFLAGS) $(SRC) tests/test_main.c -o $@

$(BUILD):
	mkdir -p $(BUILD) output

test: $(BUILD)/test_v0
	./$(BUILD)/test_v0

clean:
	rm -rf $(BUILD) output/*.csv

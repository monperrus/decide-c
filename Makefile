CC := gcc
CFLAGS := -Wall -Wextra -std=c99 -O2
LDFLAGS := -lm

TARGET := ref-implementation
SRCS := ref-implementation.c
OBJS := $(SRCS:.c=.o)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $<

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: help
help:
	@echo "Usage: make [target]"
	@echo "Targets:"
	@echo "  all   - Build the ref-implementation executable"
	@echo "  run   - Build and run with seed 0"
	@echo "  clean - Remove compiled files"
	@echo "  help  - Show this help message"

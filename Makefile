# Compiler settings
CC = gcc
CFLAGS = -Wall -Wextra -O2 -g
TARGET = hcompress

# Files
SRC = main.c compressor.c
OBJ = $(SRC:.c=.o)
HEADERS = compressor.h

# Build rules
all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

# Clean
clean:
	rm -f $(OBJ) $(TARGET) test.txt test.huff restored.txt

# Installation
install: $(TARGET)
	cp $(TARGET) /usr/local/bin/
	chmod 755 /usr/local/bin/$(TARGET)
	@echo "Installed to /usr/local/bin/$(TARGET)"

uninstall:
	rm -f /usr/local/bin/$(TARGET)
	@echo "Removed from /usr/local/bin/$(TARGET)"

# Testing
test: $(TARGET)
	@echo "=== Creating test file ==="
	@echo "This is a test file for Huffman compression algorithm." > test.txt
	@echo "Huffman coding is a lossless data compression algorithm." >> test.txt
	@echo "The algorithm builds a binary tree based on character frequencies." >> test.txt
	@echo ""
	@echo "=== Testing compression ==="
	./$(TARGET) compress test.txt test.huff
	@echo ""
	@echo "=== Testing decompression ==="
	./$(TARGET) decompress test.huff restored.txt
	@echo ""
	@echo "=== Verification ==="
	@if diff test.txt restored.txt > /dev/null; then \
		echo "✓ Files are identical - Test PASSED!"; \
	else \
		echo "✗ Files differ - Test FAILED!"; \
		diff test.txt restored.txt; \
	fi
	@echo ""
	@echo "=== File sizes ==="
	@ls -lh test.txt | awk '{print "Original:  " $$5 " - " $$9}'
	@ls -lh test.huff | awk '{print "Compressed: " $$5 " - " $$9}'
	@ls -lh restored.txt | awk '{print "Restored:   " $$5 " - " $$9}'

# Debug build
debug: CFLAGS += -DDEBUG -g
debug: clean all

# Static analysis
analyze:
	clang-tidy $(SRC) --checks=* --warnings-as-errors=*

# Memory leak check
valgrind: $(TARGET)
	valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET) compress test.txt test.huff
	valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET) decompress test.huff restored.txt

.PHONY: all clean install uninstall test debug analyze valgrind
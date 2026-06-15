CC = gcc
CFLAGS = -Wall -Wextra -Iinclude
TARGET = fintrack

SRC_DIR = src
INCLUDE_DIR = include
RELEASE_DIR = release
DIST_DIR = dist

SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(RELEASE_DIR)/%.o)
TARGET_EXEC = $(RELEASE_DIR)/$(TARGET)

all: clean compile dist

compile: create_dirs $(TARGET_EXEC)

create_dirs:
	@mkdir -p $(RELEASE_DIR)
	@mkdir -p $(DIST_DIR)

$(TARGET_EXEC): $(OBJS)
	$(CC) $(OBJS) -o $@
	@echo "✓ Compilation successful!"

$(RELEASE_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@
	@echo "  Compiled: $<"

clean:
	@rm -rf $(RELEASE_DIR)/*.o $(RELEASE_DIR)/$(TARGET)
	@rm -rf $(DIST_DIR)/*.zip
	@echo "✓ Cleaned build files"

dist: compile
	@cd .. && zip -r $(DIST_DIR)/$(TARGET).zip $(notdir $(CURDIR))/src \
		$(notdir $(CURDIR))/include \
		$(notdir $(CURDIR))/logs/transaction_log.txt \
		$(notdir $(CURDIR))/report \
		$(notdir $(CURDIR))/Makefile
	@echo "✓ Distribution created"

run: compile
	@./$(TARGET_EXEC)

help:
	@echo "Targets: compile, clean, dist, run"

.PHONY: all compile clean dist run help create_dirs

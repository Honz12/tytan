SRC_DIR := src
BUILD_DIR := build
EXEC_NAME := tytan
CC := gcc

SRCCF := $(wildcard $(SRC_DIR)/*.c)
SRCHF := $(wildcard $(SRC_DIR)/*.h)

$(BUILD_DIR)/$(EXEC_NAME): $(BUILD_DIR) $(SRCCF) $(SRCHF)
	$(CC) -o $(BUILD_DIR)/$(EXEC_NAME) $(SRCCF)

$(BUILD):
	mkdir -p $(BUILD_DIR)

clean:
	rm -fr $(BUILD_DIR)

.PHONY: clean

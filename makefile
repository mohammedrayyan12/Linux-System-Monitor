#  compiler to use
CC = gcc

# Compiler flags (-Wall shows all warnings, -g is for debugging)
CFLAGS = -Wall -g

# Libraries to link
LDFLAGS = -lncurses

# file containing main() 
MAIN_FILE = procView

# folder containing compiled code
BUILD_DIR = ./compiledCode

# The name of your final program
TARGET = $(BUILD_DIR)/$(MAIN_FILE)

# List of source files
#SRCS = sys_info.c process_info.c memory_info.c ui_menu.c battery_info.c $(MAIN_FILE).c
SRCS = ./*.c


# The default rule: build the target
all: $(TARGET)

# use pipe to not recompile every time
$(TARGET): $(SRCS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET) $(LDFLAGS)

# Rule to create folder if not exist
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Rule to clean up the folder
clean:
	rm -rf $(BUILD_DIR)

# Rule to run
run:
	$(TARGET)
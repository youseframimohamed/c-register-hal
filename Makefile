CC = gcc

CFLAGS = -std=c99 -Wall -Wextra -Wpedantic -Werror
INCLUDES = -Iinclude
SOURCES = src/reg_access.c src/gpio.c tests/test_hal.c

.PHONY: all test clean

ifeq ($(OS),Windows_NT)

TARGET = test_hal.exe

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(INCLUDES) $(SOURCES) -o $(TARGET)

test: $(TARGET)
	cmd /C "$(TARGET)"

clean:
	cmd /C "del /F /Q test_hal.exe test_hal test_hal_sanitized.exe test_hal_sanitized 2>NUL"

else

TARGET = test_hal
SANITIZER_FLAGS = -fsanitize=address,undefined -fno-omit-frame-pointer -g

.PHONY: sanitize

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(INCLUDES) $(SOURCES) -o $(TARGET)

test: $(TARGET)
	./$(TARGET)

# Linux/WSL only. MinGW does not support this target in our setup.
test_hal_sanitized: $(SOURCES)
	$(CC) $(CFLAGS) $(SANITIZER_FLAGS) $(INCLUDES) $(SOURCES) -o $@

sanitize: test_hal_sanitized
	./test_hal_sanitized

clean:
	rm -f test_hal test_hal.exe test_hal_sanitized

endif
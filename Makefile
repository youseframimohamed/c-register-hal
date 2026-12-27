CC = gcc

CFLAGS = -std=c99 -Wall -Wextra -Wpedantic -Werror
INCLUDES = -Iinclude

TARGET = test_hal
SOURCES = src/reg_access.c src/gpio.c tests/test_hal.c

.PHONY: all test clean

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(INCLUDES) $(SOURCES) -o $(TARGET)

test: $(TARGET)
	./$(TARGET)

ifeq ($(OS),Windows_NT)

clean:
	cmd /C "del /F /Q test_hal.exe test_hal test_hal_sanitized.exe test_hal_sanitized 2>NUL"

else

clean:
	rm -f test_hal test_hal.exe test_hal_sanitized

endif
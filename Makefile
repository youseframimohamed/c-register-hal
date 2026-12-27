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

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(INCLUDES) $(SOURCES) -o $(TARGET)

test: $(TARGET)
	./$(TARGET)

clean:
	rm -f test_hal test_hal.exe test_hal_sanitized

endif
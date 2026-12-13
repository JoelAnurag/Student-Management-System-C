CC = gcc
CFLAGS = -Wall -Wextra -Werror -Wpedantic -std=c11 -Iinclude
SRC = src/main.c src/student.c src/input.c src/storage.c
TARGET = sms.exe

.PHONY: all test clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

test: tests/test_core.c src/student.c src/input.c src/storage.c
	$(CC) $(CFLAGS) tests/test_core.c src/student.c src/input.c src/storage.c -o test_core.exe
	./test_core.exe

clean:
	rm -f $(TARGET) test_core.exe students.dat test_students.dat

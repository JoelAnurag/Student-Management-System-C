# Student Management System (C)

A modular, console-based Student Management System written in standard C (`-std=c11`) with zero external libraries.

## Features

- **Add, Edit & Delete** student records (with confirmation on delete)
- **Stores** Student ID, Roll Number, Name, and marks for 5 subjects (`Mathematics`, `Science`, `English`, `History`, `Computer Sci`)
- **Automatic Calculations** for Total Marks, Average, and Grade (`A: 90+`, `B: 80+`, `C: 70+`, `D: 60+`, `F: <60`)
- **Search** students by exact ID or case-insensitive partial Name
- **Formatted Table View** with class average and highest total summary
- **Permanent File Storage** in `students.dat` using atomic binary writes with header validation
- **Input Validation** protecting against invalid numbers, empty/invalid names, duplicate IDs/roll numbers, and buffer overflows

## Build & Run

Using GCC:

```bash
gcc -Wall -Wextra -Werror -Wpedantic -std=c11 -Iinclude src/main.c src/student.c src/input.c src/storage.c -o sms.exe
./sms.exe
```

Or using `make`:

```bash
make
./sms.exe
```

## Run Unit Tests

```bash
gcc -Wall -Wextra -Werror -Wpedantic -std=c11 -Iinclude tests/test_core.c src/student.c src/input.c src/storage.c -o test_core.exe
./test_core.exe
```

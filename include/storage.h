#ifndef STORAGE_H
#define STORAGE_H

#include "student.h"

#define DEFAULT_DATA_FILE "students.dat"

typedef enum {
    STORAGE_OK = 0,
    STORAGE_NOT_FOUND,
    STORAGE_IO_ERROR,
    STORAGE_FORMAT_ERROR,
    STORAGE_MEMORY_ERROR
} StorageStatus;

StorageStatus save_students(const StudentList *list, const char *filename);
StorageStatus load_students(StudentList *list, const char *filename);
const char *storage_status_message(StorageStatus status);

#endif /* STORAGE_H */

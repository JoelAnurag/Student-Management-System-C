#include "storage.h"

#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_MAGIC 0x534D5331u /* "SMS1" */
#define FILE_VERSION 1u
#define MAX_REASONABLE_RECORDS 1000000u

typedef struct {
    uint32_t magic;
    uint32_t version;
    uint32_t count;
} FileHeader;

StorageStatus save_students(const StudentList *list, const char *filename) {
    char temp_filename[512];
    FILE *fp;
    FileHeader header;
    size_t written;

    if (list == NULL || filename == NULL) {
        return STORAGE_IO_ERROR;
    }

    if (snprintf(temp_filename, sizeof(temp_filename), "%s.tmp", filename) >=
        (int)sizeof(temp_filename)) {
        return STORAGE_IO_ERROR;
    }

    fp = fopen(temp_filename, "wb");
    if (fp == NULL) {
        return STORAGE_IO_ERROR;
    }

    header.magic = FILE_MAGIC;
    header.version = FILE_VERSION;
    header.count = (uint32_t)list->count;

    if (fwrite(&header, sizeof(header), 1, fp) != 1) {
        fclose(fp);
        remove(temp_filename);
        return STORAGE_IO_ERROR;
    }

    if (list->count > 0) {
        written = fwrite(list->data, sizeof(Student), list->count, fp);
        if (written != list->count) {
            fclose(fp);
            remove(temp_filename);
            return STORAGE_IO_ERROR;
        }
    }

    if (fclose(fp) != 0) {
        remove(temp_filename);
        return STORAGE_IO_ERROR;
    }

    /* Replace existing file safely after temporary write succeeds */
    remove(filename);
    if (rename(temp_filename, filename) != 0) {
        remove(temp_filename);
        return STORAGE_IO_ERROR;
    }

    return STORAGE_OK;
}

StorageStatus load_students(StudentList *list, const char *filename) {
    FILE *fp;
    FileHeader header;
    size_t i;

    if (list == NULL || filename == NULL) {
        return STORAGE_IO_ERROR;
    }

    errno = 0;
    fp = fopen(filename, "rb");
    if (fp == NULL) {
        if (errno == ENOENT) {
            return STORAGE_NOT_FOUND;
        }
        return STORAGE_IO_ERROR;
    }

    if (fread(&header, sizeof(header), 1, fp) != 1) {
        fclose(fp);
        return STORAGE_FORMAT_ERROR;
    }

    if (header.magic != FILE_MAGIC || header.version != FILE_VERSION ||
        header.count > MAX_REASONABLE_RECORDS) {
        fclose(fp);
        return STORAGE_FORMAT_ERROR;
    }

    if (header.count > 0) {
        if (!ensure_list_capacity(list, header.count)) {
            fclose(fp);
            return STORAGE_MEMORY_ERROR;
        }

        if (fread(list->data, sizeof(Student), header.count, fp) != header.count) {
            fclose(fp);
            return STORAGE_FORMAT_ERROR;
        }
    }

    list->count = header.count;
    fclose(fp);

    /* Ensure derived fields (total, average, grade) and null-termination are valid */
    for (i = 0; i < list->count; i++) {
        list->data[i].name[MAX_NAME_LEN - 1] = '\0';
        calculate_student_metrics(&list->data[i]);
    }

    return STORAGE_OK;
}

const char *storage_status_message(StorageStatus status) {
    switch (status) {
        case STORAGE_OK:
            return "Operation completed successfully.";
        case STORAGE_NOT_FOUND:
            return "Data file does not exist yet (starting with an empty list).";
        case STORAGE_IO_ERROR:
            return "File I/O error occurred while accessing storage.";
        case STORAGE_FORMAT_ERROR:
            return "Data file is corrupted or in an unsupported format.";
        case STORAGE_MEMORY_ERROR:
            return "Memory allocation failed while loading records.";
        default:
            return "Unknown storage error.";
    }
}

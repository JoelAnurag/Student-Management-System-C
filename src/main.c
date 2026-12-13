#include "input.h"
#include "storage.h"
#include "student.h"

#include <stdio.h>

static void print_banner(size_t record_count) {
    printf("\n============================================================\n");
    printf("              STUDENT MANAGEMENT SYSTEM (C)                 \n");
    printf("============================================================\n");
    printf("  Records loaded: %zu   |   Storage: %s\n",
           record_count, DEFAULT_DATA_FILE);
    printf("  Grading Scale : A (90+)  B (80+)  C (70+)  D (60+)  F (<60)\n");
    printf("------------------------------------------------------------\n");
}

static void print_main_menu(void) {
    printf("  1. Add Student Record\n");
    printf("  2. Edit Student Record\n");
    printf("  3. Delete Student Record\n");
    printf("  4. Search Students (by ID or Name)\n");
    printf("  5. Display All Students\n");
    printf("  6. Save Records Manually\n");
    printf("  0. Exit\n");
    printf("------------------------------------------------------------\n");
}

int main(void) {
    StudentList students;
    StorageStatus load_status;
    int choice;

    if (!init_student_list(&students)) {
        fprintf(stderr, "Fatal Error: Unable to allocate memory for student list.\n");
        return 1;
    }

    load_status = load_students(&students, DEFAULT_DATA_FILE);
    if (load_status == STORAGE_OK) {
        printf("[OK] Loaded %zu student record(s) from '%s'.\n",
               students.count, DEFAULT_DATA_FILE);
    } else if (load_status == STORAGE_NOT_FOUND) {
        printf("[Info] %s\n", storage_status_message(load_status));
    } else {
        printf("[!] Warning: %s\n", storage_status_message(load_status));
    }

    for (;;) {
        print_banner(students.count);
        print_main_menu();

        if (!read_int_in_range("Enter your choice (0-6): ", 0, 6, &choice)) {
            printf("\nInput stream closed. Exiting...\n");
            break;
        }

        switch (choice) {
            case 1:
                prompt_add_student(&students, DEFAULT_DATA_FILE);
                pause_for_enter();
                break;
            case 2:
                prompt_edit_student(&students, DEFAULT_DATA_FILE);
                pause_for_enter();
                break;
            case 3:
                prompt_delete_student(&students, DEFAULT_DATA_FILE);
                pause_for_enter();
                break;
            case 4:
                prompt_search_students(&students);
                pause_for_enter();
                break;
            case 5:
                display_all_students(&students);
                pause_for_enter();
                break;
            case 6: {
                StorageStatus save_status = save_students(&students, DEFAULT_DATA_FILE);
                if (save_status == STORAGE_OK) {
                    printf("  [OK] %zu record(s) saved to '%s'.\n",
                           students.count, DEFAULT_DATA_FILE);
                } else {
                    printf("  [!] Error saving records: %s\n",
                           storage_status_message(save_status));
                }
                pause_for_enter();
                break;
            }
            case 0: {
                StorageStatus save_status = save_students(&students, DEFAULT_DATA_FILE);
                if (save_status != STORAGE_OK) {
                    printf("  [!] Warning on exit save: %s\n",
                           storage_status_message(save_status));
                } else {
                    printf("\n[OK] All %zu record(s) saved to '%s'. Goodbye!\n",
                           students.count, DEFAULT_DATA_FILE);
                }
                free_student_list(&students);
                return 0;
            }
            default:
                printf("  [!] Invalid option.\n");
                break;
        }
    }

    free_student_list(&students);
    return 0;
}

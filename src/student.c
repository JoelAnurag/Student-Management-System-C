#include "student.h"
#include "input.h"
#include "storage.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char *SUBJECT_NAMES[NUM_SUBJECTS] = {
    "Mathematics",
    "Science",
    "English",
    "History",
    "Computer Sci"
};

static const char *TABLE_BORDER =
    "+-------+-------+--------------------+-------+-------+-------+-------+-------+-------+-------+-------+";

int init_student_list(StudentList *list) {
    if (list == NULL) {
        return 0;
    }

    list->data = malloc(INITIAL_CAPACITY * sizeof(Student));
    if (list->data == NULL) {
        list->count = 0;
        list->capacity = 0;
        return 0;
    }

    list->count = 0;
    list->capacity = INITIAL_CAPACITY;
    return 1;
}

void free_student_list(StudentList *list) {
    if (list == NULL) {
        return;
    }

    free(list->data);
    list->data = NULL;
    list->count = 0;
    list->capacity = 0;
}

int ensure_list_capacity(StudentList *list, size_t min_capacity) {
    size_t new_capacity;
    Student *resized;

    if (list == NULL) {
        return 0;
    }

    if (list->capacity >= min_capacity) {
        return 1;
    }

    new_capacity = (list->capacity == 0) ? INITIAL_CAPACITY : list->capacity;
    while (new_capacity < min_capacity) {
        if (new_capacity > (size_t)-1 / 2) {
            return 0;
        }
        new_capacity *= 2;
    }

    resized = realloc(list->data, new_capacity * sizeof(Student));
    if (resized == NULL) {
        return 0;
    }

    list->data = resized;
    list->capacity = new_capacity;
    return 1;
}

char calculate_grade(float average) {
    if (average >= 90.0f) {
        return 'A';
    }
    if (average >= 80.0f) {
        return 'B';
    }
    if (average >= 70.0f) {
        return 'C';
    }
    if (average >= 60.0f) {
        return 'D';
    }
    return 'F';
}

void calculate_student_metrics(Student *student) {
    float sum = 0.0f;
    size_t i;

    if (student == NULL) {
        return;
    }

    for (i = 0; i < NUM_SUBJECTS; i++) {
        sum += student->marks[i];
    }

    student->total = sum;
    student->average = sum / (float)NUM_SUBJECTS;
    student->grade = calculate_grade(student->average);
}

int find_student_index_by_id(const StudentList *list, int id) {
    size_t i;

    if (list == NULL) {
        return -1;
    }

    for (i = 0; i < list->count; i++) {
        if (list->data[i].id == id) {
            return (int)i;
        }
    }

    return -1;
}

int find_student_index_by_roll(const StudentList *list, int roll_number) {
    size_t i;

    if (list == NULL) {
        return -1;
    }

    for (i = 0; i < list->count; i++) {
        if (list->data[i].roll_number == roll_number) {
            return (int)i;
        }
    }

    return -1;
}

int add_student_record(StudentList *list, const Student *student) {
    if (list == NULL || student == NULL) {
        return 0;
    }

    if (!ensure_list_capacity(list, list->count + 1)) {
        return 0;
    }

    list->data[list->count] = *student;
    list->count++;
    return 1;
}

int remove_student_at(StudentList *list, size_t index) {
    size_t i;

    if (list == NULL || index >= list->count) {
        return 0;
    }

    for (i = index; i + 1 < list->count; i++) {
        list->data[i] = list->data[i + 1];
    }

    list->count--;
    return 1;
}

static void save_with_feedback(const StudentList *list, const char *filename) {
    StorageStatus status;

    if (filename == NULL) {
        return;
    }

    status = save_students(list, filename);
    if (status == STORAGE_OK) {
        printf("  [OK] Changes saved to '%s'.\n", filename);
    } else {
        printf("  [!] Warning: Could not save to '%s' (%s).\n",
               filename, storage_status_message(status));
    }
}

static void print_table_header(void) {
    printf("\n%s\n", TABLE_BORDER);
    printf("| %-5s | %-5s | %-18s | %5s | %5s | %5s | %5s | %5s | %5s | %5s | %-5s |\n",
           "ID", "Roll", "Name", "Math", "Sci", "Eng", "Hist", "CS", "Total", "Avg", "Grade");
    printf("%s\n", TABLE_BORDER);
}

static void format_table_name(const char *src, char *dest, size_t max_chars) {
    size_t len = strlen(src);

    if (len <= max_chars) {
        strcpy(dest, src);
    } else {
        memcpy(dest, src, max_chars - 3);
        dest[max_chars - 3] = '.';
        dest[max_chars - 2] = '.';
        dest[max_chars - 1] = '.';
        dest[max_chars] = '\0';
    }
}

static void print_student_row(const Student *student) {
    char display_name[19];

    format_table_name(student->name, display_name, 18);
    printf("| %-5d | %-5d | %-18s | %5.1f | %5.1f | %5.1f | %5.1f | %5.1f | %5.1f | %5.1f |   %c   |\n",
           student->id,
           student->roll_number,
           display_name,
           student->marks[0],
           student->marks[1],
           student->marks[2],
           student->marks[3],
           student->marks[4],
           student->total,
           student->average,
           student->grade);
}

static void print_table_footer(size_t count, float avg_sum, float max_total,
                               const char *top_student_name) {
    printf("%s\n", TABLE_BORDER);
    if (count > 0) {
        printf("Showing %zu student(s) | Class Average: %.2f | Highest Total: %.1f (%s)\n",
               count, avg_sum / (float)count, max_total, top_student_name);
    }
}

void print_student_details(const Student *student) {
    size_t i;

    if (student == NULL) {
        return;
    }

    printf("\n+------------------------------------------+\n");
    printf("|             STUDENT RECORD               |\n");
    printf("+------------------------------------------+\n");
    printf("  ID          : %d\n", student->id);
    printf("  Roll Number : %d\n", student->roll_number);
    printf("  Name        : %s\n", student->name);
    printf("  ----------------------------------------\n");
    for (i = 0; i < NUM_SUBJECTS; i++) {
        printf("  %-13s: %6.2f / %.0f\n",
               SUBJECT_NAMES[i], student->marks[i], MAX_MARKS);
    }
    printf("  ----------------------------------------\n");
    printf("  Total Marks : %.2f / %.0f\n",
           student->total, MAX_MARKS * (float)NUM_SUBJECTS);
    printf("  Average     : %.2f%%\n", student->average);
    printf("  Grade       : %c\n", student->grade);
    printf("+------------------------------------------+\n");
}

static int read_marks_for_student(Student *student) {
    size_t i;
    char prompt[80];

    for (i = 0; i < NUM_SUBJECTS; i++) {
        snprintf(prompt, sizeof(prompt), "  Enter %-13s marks (0 - 100): ",
                 SUBJECT_NAMES[i]);
        if (!read_float_in_range(prompt, MIN_MARKS, MAX_MARKS, &student->marks[i])) {
            return 0;
        }
    }

    calculate_student_metrics(student);
    return 1;
}

static int read_unique_id(const StudentList *list, int *out_id) {
    for (;;) {
        int id;
        if (!read_int_in_range("Enter Student ID (1-99999, or 0 to cancel): ",
                               0, MAX_ID, &id)) {
            return 0;
        }
        if (id == 0) {
            return 0;
        }
        if (find_student_index_by_id(list, id) != -1) {
            printf("  [!] A student with ID %d already exists. Please enter a unique ID.\n", id);
            continue;
        }
        *out_id = id;
        return 1;
    }
}

static int read_unique_roll(const StudentList *list, int exclude_index, int *out_roll) {
    for (;;) {
        int roll;
        int existing;

        if (!read_int_in_range("Enter Roll Number (1-99999, or 0 to cancel): ",
                               0, MAX_ROLL, &roll)) {
            return 0;
        }
        if (roll == 0) {
            return 0;
        }

        existing = find_student_index_by_roll(list, roll);
        if (existing != -1 && existing != exclude_index) {
            printf("  [!] Roll Number %d is already assigned. Please enter a unique Roll Number.\n",
                   roll);
            continue;
        }

        *out_roll = roll;
        return 1;
    }
}

void prompt_add_student(StudentList *list, const char *filename) {
    Student student;

    printf("\n=== Add New Student ===\n");
    memset(&student, 0, sizeof(student));

    if (!read_unique_id(list, &student.id)) {
        printf("  Operation cancelled.\n");
        return;
    }

    if (!read_unique_roll(list, -1, &student.roll_number)) {
        printf("  Operation cancelled.\n");
        return;
    }

    if (!read_nonempty_name("Enter Student Name: ", student.name, sizeof(student.name))) {
        printf("  Operation cancelled.\n");
        return;
    }

    printf("Enter marks for %d subjects:\n", NUM_SUBJECTS);
    if (!read_marks_for_student(&student)) {
        printf("  Operation cancelled.\n");
        return;
    }

    if (!add_student_record(list, &student)) {
        printf("  [!] Error: Out of memory. Could not add student.\n");
        return;
    }

    printf("\n  [OK] Student added successfully!\n");
    print_student_details(&student);
    save_with_feedback(list, filename);
}

void prompt_edit_student(StudentList *list, const char *filename) {
    int id;
    int index;
    int choice;
    Student updated;

    printf("\n=== Edit Student Record ===\n");
    if (list->count == 0) {
        printf("  No student records found.\n");
        return;
    }

    if (!read_int_in_range("Enter Student ID to edit (or 0 to cancel): ",
                           0, MAX_ID, &id) || id == 0) {
        printf("  Operation cancelled.\n");
        return;
    }

    index = find_student_index_by_id(list, id);
    if (index == -1) {
        printf("  [!] No student found with ID %d.\n", id);
        return;
    }

    printf("\nCurrent Record:");
    print_student_details(&list->data[index]);

    printf("\nWhat would you like to edit?\n");
    printf("  1. Name\n");
    printf("  2. Roll Number\n");
    printf("  3. Subject Marks\n");
    printf("  4. All Details (Name, Roll Number, Marks)\n");
    printf("  0. Cancel\n");

    if (!read_int_in_range("Choose an option (0-4): ", 0, 4, &choice) || choice == 0) {
        printf("  Edit cancelled.\n");
        return;
    }

    updated = list->data[index];

    if (choice == 1 || choice == 4) {
        if (!read_nonempty_name("Enter new Student Name: ", updated.name, sizeof(updated.name))) {
            printf("  Edit cancelled.\n");
            return;
        }
    }

    if (choice == 2 || choice == 4) {
        if (!read_unique_roll(list, index, &updated.roll_number)) {
            printf("  Edit cancelled.\n");
            return;
        }
    }

    if (choice == 3 || choice == 4) {
        printf("Enter new marks for %d subjects:\n", NUM_SUBJECTS);
        if (!read_marks_for_student(&updated)) {
            printf("  Edit cancelled.\n");
            return;
        }
    }

    calculate_student_metrics(&updated);
    list->data[index] = updated;

    printf("\n  [OK] Student record updated!\n");
    print_student_details(&list->data[index]);
    save_with_feedback(list, filename);
}

void prompt_delete_student(StudentList *list, const char *filename) {
    int id;
    int index;
    int confirmed = 0;

    printf("\n=== Delete Student Record ===\n");
    if (list->count == 0) {
        printf("  No student records found.\n");
        return;
    }

    if (!read_int_in_range("Enter Student ID to delete (or 0 to cancel): ",
                           0, MAX_ID, &id) || id == 0) {
        printf("  Operation cancelled.\n");
        return;
    }

    index = find_student_index_by_id(list, id);
    if (index == -1) {
        printf("  [!] No student found with ID %d.\n", id);
        return;
    }

    print_student_details(&list->data[index]);
    if (!read_yes_no("Are you sure you want to delete this record? (y/n): ", &confirmed)) {
        printf("  Deletion cancelled.\n");
        return;
    }

    if (!confirmed) {
        printf("  Deletion cancelled.\n");
        return;
    }

    remove_student_at(list, (size_t)index);
    printf("  [OK] Student ID %d deleted.\n", id);
    save_with_feedback(list, filename);
}

static void search_by_id(const StudentList *list) {
    int id;
    int index;

    if (!read_int_in_range("Enter Student ID to search (or 0 to cancel): ",
                           0, MAX_ID, &id) || id == 0) {
        printf("  Search cancelled.\n");
        return;
    }

    index = find_student_index_by_id(list, id);
    if (index == -1) {
        printf("  No student found with ID %d.\n", id);
        return;
    }

    print_student_details(&list->data[index]);
}

static void search_by_name(const StudentList *list) {
    char query[MAX_NAME_LEN];
    size_t i;
    size_t matches = 0;
    float avg_sum = 0.0f;
    float max_total = -1.0f;
    const char *top_name = "";
    int status;

    for (;;) {
        status = read_line("Enter name (or part of name) to search: ", query, sizeof(query));
        if (status == 0) {
            printf("  Search cancelled.\n");
            return;
        }
        if (status == -1) {
            printf("  [!] Search query too long. Please enter up to %zu characters.\n",
                   sizeof(query) - 1);
            continue;
        }
        trim_whitespace(query);
        if (query[0] == '\0') {
            printf("  [!] Search query cannot be empty.\n");
            continue;
        }
        break;
    }

    for (i = 0; i < list->count; i++) {
        if (contains_ignore_case(list->data[i].name, query)) {
            if (matches == 0) {
                print_table_header();
            }
            print_student_row(&list->data[i]);
            avg_sum += list->data[i].average;
            if (list->data[i].total > max_total) {
                max_total = list->data[i].total;
                top_name = list->data[i].name;
            }
            matches++;
        }
    }

    if (matches == 0) {
        printf("  No students matched \"%s\".\n", query);
    } else {
        print_table_footer(matches, avg_sum, max_total, top_name);
    }
}

void prompt_search_students(const StudentList *list) {
    int choice;

    printf("\n=== Search Students ===\n");
    if (list->count == 0) {
        printf("  No student records available to search.\n");
        return;
    }

    printf("  1. Search by ID\n");
    printf("  2. Search by Name\n");
    printf("  0. Back to Main Menu\n");

    if (!read_int_in_range("Choose search option (0-2): ", 0, 2, &choice) || choice == 0) {
        return;
    }

    if (choice == 1) {
        search_by_id(list);
    } else {
        search_by_name(list);
    }
}

void display_all_students(const StudentList *list) {
    size_t i;
    float avg_sum = 0.0f;
    float max_total = -1.0f;
    const char *top_name = "";

    printf("\n=== All Student Records ===\n");
    if (list == NULL || list->count == 0) {
        printf("  No student records found. Choose 'Add Student' to create one.\n");
        return;
    }

    print_table_header();
    for (i = 0; i < list->count; i++) {
        print_student_row(&list->data[i]);
        avg_sum += list->data[i].average;
        if (list->data[i].total > max_total) {
            max_total = list->data[i].total;
            top_name = list->data[i].name;
        }
    }
    print_table_footer(list->count, avg_sum, max_total, top_name);
}

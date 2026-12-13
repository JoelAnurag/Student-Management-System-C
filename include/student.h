#ifndef STUDENT_H
#define STUDENT_H

#include <stddef.h>

#define MAX_NAME_LEN 50
#define NUM_SUBJECTS 5
#define MIN_ID 1
#define MAX_ID 99999
#define MIN_ROLL 1
#define MAX_ROLL 99999
#define MIN_MARKS 0.0f
#define MAX_MARKS 100.0f
#define INITIAL_CAPACITY 8

extern const char *SUBJECT_NAMES[NUM_SUBJECTS];

typedef struct {
    int id;
    int roll_number;
    char name[MAX_NAME_LEN];
    float marks[NUM_SUBJECTS];
    float total;
    float average;
    char grade;
} Student;

typedef struct {
    Student *data;
    size_t count;
    size_t capacity;
} StudentList;

/* List lifecycle management */
int init_student_list(StudentList *list);
void free_student_list(StudentList *list);
int ensure_list_capacity(StudentList *list, size_t min_capacity);

/* Calculations */
char calculate_grade(float average);
void calculate_student_metrics(Student *student);

/* Core data operations */
int find_student_index_by_id(const StudentList *list, int id);
int find_student_index_by_roll(const StudentList *list, int roll_number);
int add_student_record(StudentList *list, const Student *student);
int remove_student_at(StudentList *list, size_t index);

/* Interactive user workflows */
void prompt_add_student(StudentList *list, const char *filename);
void prompt_edit_student(StudentList *list, const char *filename);
void prompt_delete_student(StudentList *list, const char *filename);
void prompt_search_students(const StudentList *list);
void display_all_students(const StudentList *list);
void print_student_details(const Student *student);

#endif /* STUDENT_H */

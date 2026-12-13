#include "input.h"
#include "storage.h"
#include "student.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

static int float_near(float a, float b) {
    return fabsf(a - b) < 0.01f;
}

static void test_grade_and_metrics(void) {
    Student s;
    memset(&s, 0, sizeof(s));

    s.marks[0] = 95.0f;
    s.marks[1] = 90.0f;
    s.marks[2] = 92.0f;
    s.marks[3] = 88.0f;
    s.marks[4] = 95.0f;
    calculate_student_metrics(&s);

    assert(float_near(s.total, 460.0f));
    assert(float_near(s.average, 92.0f));
    assert(s.grade == 'A');

    assert(calculate_grade(90.0f) == 'A');
    assert(calculate_grade(89.9f) == 'B');
    assert(calculate_grade(80.0f) == 'B');
    assert(calculate_grade(70.0f) == 'C');
    assert(calculate_grade(60.0f) == 'D');
    assert(calculate_grade(59.9f) == 'F');
    assert(calculate_grade(0.0f) == 'F');
}

static void test_list_operations_and_persistence(void) {
    const char *test_file = "test_students.dat";
    StudentList list;
    StudentList loaded;
    int i;

    remove(test_file);

    assert(init_student_list(&list) == 1);
    assert(list.count == 0);

    /* Add 10 students to verify dynamic reallocation past INITIAL_CAPACITY (8) */
    for (i = 0; i < 10; i++) {
        Student s;
        memset(&s, 0, sizeof(s));
        s.id = 100 + i;
        s.roll_number = 1 + i;
        snprintf(s.name, sizeof(s.name), "Student %d", i);
        s.marks[0] = 70.0f + (float)i;
        s.marks[1] = 75.0f;
        s.marks[2] = 80.0f;
        s.marks[3] = 85.0f;
        s.marks[4] = 90.0f;
        calculate_student_metrics(&s);
        assert(add_student_record(&list, &s) == 1);
    }

    assert(list.count == 10);
    assert(list.capacity >= 10);
    assert(find_student_index_by_id(&list, 105) == 5);
    assert(find_student_index_by_id(&list, 999) == -1);
    assert(find_student_index_by_roll(&list, 6) == 5);

    /* Save and reload */
    assert(save_students(&list, test_file) == STORAGE_OK);
    assert(init_student_list(&loaded) == 1);
    assert(load_students(&loaded, test_file) == STORAGE_OK);
    assert(loaded.count == 10);
    assert(strcmp(loaded.data[4].name, "Student 4") == 0);
    assert(float_near(loaded.data[4].total, list.data[4].total));
    assert(loaded.data[4].grade == list.data[4].grade);

    /* Remove middle element */
    assert(remove_student_at(&loaded, 4) == 1);
    assert(loaded.count == 9);
    assert(find_student_index_by_id(&loaded, 104) == -1);
    assert(find_student_index_by_id(&loaded, 105) == 4);

    /* Missing file check */
    assert(load_students(&loaded, "nonexistent_file_xyz.dat") == STORAGE_NOT_FOUND);

    free_student_list(&list);
    free_student_list(&loaded);
    remove(test_file);
}

static void test_string_helpers(void) {
    char buf[32] = "   Alice   Smith   ";
    trim_whitespace(buf);
    assert(strcmp(buf, "Alice   Smith") == 0);

    assert(equals_ignore_case("Yes", "yes") == 1);
    assert(equals_ignore_case("Yes", "no") == 0);
    assert(contains_ignore_case("Alice Johnson", "JOHN") == 1);
    assert(contains_ignore_case("Alice Johnson", "bob") == 0);
}

int main(void) {
    test_grade_and_metrics();
    test_list_operations_and_persistence();
    test_string_helpers();
    printf("All unit tests passed successfully!\n");
    return 0;
}

#ifndef INPUT_H
#define INPUT_H

#include <stddef.h>

/* String utilities */
void trim_whitespace(char *str);
int equals_ignore_case(const char *a, const char *b);
int contains_ignore_case(const char *haystack, const char *needle);

/* Safe user input functions (return 1 on success, 0 on EOF) */
int read_line(const char *prompt, char *buffer, size_t size);
int read_nonempty_name(const char *prompt, char *buffer, size_t size);
int read_int_in_range(const char *prompt, int min_val, int max_val, int *out_value);
int read_float_in_range(const char *prompt, float min_val, float max_val, float *out_value);
int read_yes_no(const char *prompt, int *out_yes);
void pause_for_enter(void);

#endif /* INPUT_H */

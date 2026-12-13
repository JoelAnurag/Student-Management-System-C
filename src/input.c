#include "input.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void flush_stdin_line(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* Discard remaining characters on the current input line */
    }
}

void trim_whitespace(char *str) {
    size_t len;
    size_t start = 0;

    if (str == NULL) {
        return;
    }

    len = strlen(str);
    while (start < len && isspace((unsigned char)str[start])) {
        start++;
    }

    if (start > 0) {
        memmove(str, str + start, len - start + 1);
        len -= start;
    }

    while (len > 0 && isspace((unsigned char)str[len - 1])) {
        str[len - 1] = '\0';
        len--;
    }
}

int equals_ignore_case(const char *a, const char *b) {
    if (a == NULL || b == NULL) {
        return 0;
    }

    while (*a != '\0' && *b != '\0') {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }

    return (*a == '\0' && *b == '\0');
}

int contains_ignore_case(const char *haystack, const char *needle) {
    size_t needle_len;
    size_t i;

    if (haystack == NULL || needle == NULL) {
        return 0;
    }

    needle_len = strlen(needle);
    if (needle_len == 0) {
        return 1;
    }

    for (i = 0; haystack[i] != '\0'; i++) {
        size_t j = 0;
        while (j < needle_len && haystack[i + j] != '\0' &&
               tolower((unsigned char)haystack[i + j]) ==
                   tolower((unsigned char)needle[j])) {
            j++;
        }
        if (j == needle_len) {
            return 1;
        }
    }

    return 0;
}

/*
 * Returns:
 *   1  = line read completely
 *  -1  = input exceeded buffer size (excess characters flushed)
 *   0  = EOF reached before reading any characters
 */
int read_line(const char *prompt, char *buffer, size_t size) {
    char *newline;

    if (buffer == NULL || size < 2) {
        return 0;
    }

    if (prompt != NULL) {
        printf("%s", prompt);
        fflush(stdout);
    }

    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
        return 0;
    }

    newline = strchr(buffer, '\n');
    if (newline != NULL) {
        *newline = '\0';
        return 1;
    }

    if (feof(stdin)) {
        return 1;
    }

    flush_stdin_line();
    return -1;
}

static int is_valid_name(const char *name) {
    int has_alpha = 0;
    size_t i;

    for (i = 0; name[i] != '\0'; i++) {
        unsigned char c = (unsigned char)name[i];
        if (isalpha(c)) {
            has_alpha = 1;
        } else if (c != ' ' && c != '-' && c != '\'' && c != '.') {
            return 0;
        }
    }

    return has_alpha;
}

int read_nonempty_name(const char *prompt, char *buffer, size_t size) {
    for (;;) {
        int status = read_line(prompt, buffer, size);
        if (status == 0) {
            return 0;
        }
        if (status == -1) {
            printf("  [!] Input too long (maximum %zu characters). Please try again.\n",
                   size - 1);
            continue;
        }

        trim_whitespace(buffer);
        if (buffer[0] == '\0') {
            printf("  [!] Input cannot be empty. Please try again.\n");
            continue;
        }

        if (!is_valid_name(buffer)) {
            printf("  [!] Please enter a valid name (letters, spaces, '.', '-', '\'' only).\n");
            continue;
        }

        return 1;
    }
}

int read_int_in_range(const char *prompt, int min_val, int max_val, int *out_value) {
    char buffer[64];

    for (;;) {
        char *endptr = NULL;
        long parsed;
        int status = read_line(prompt, buffer, sizeof(buffer));

        if (status == 0) {
            return 0;
        }
        if (status == -1) {
            printf("  [!] Input too long. Please enter a number between %d and %d.\n",
                   min_val, max_val);
            continue;
        }

        trim_whitespace(buffer);
        if (buffer[0] == '\0') {
            printf("  [!] Input cannot be empty. Please enter a whole number (%d - %d).\n",
                   min_val, max_val);
            continue;
        }

        errno = 0;
        parsed = strtol(buffer, &endptr, 10);
        if (errno == ERANGE || endptr == buffer || *endptr != '\0') {
            printf("  [!] Invalid integer. Please enter a whole number (%d - %d).\n",
                   min_val, max_val);
            continue;
        }

        if (parsed < (long)min_val || parsed > (long)max_val) {
            printf("  [!] Out of range. Please enter a value between %d and %d.\n",
                   min_val, max_val);
            continue;
        }

        *out_value = (int)parsed;
        return 1;
    }
}

int read_float_in_range(const char *prompt, float min_val, float max_val, float *out_value) {
    char buffer[64];

    for (;;) {
        char *endptr = NULL;
        double parsed;
        int status = read_line(prompt, buffer, sizeof(buffer));

        if (status == 0) {
            return 0;
        }
        if (status == -1) {
            printf("  [!] Input too long. Please enter a number between %.2f and %.2f.\n",
                   min_val, max_val);
            continue;
        }

        trim_whitespace(buffer);
        if (buffer[0] == '\0') {
            printf("  [!] Input cannot be empty. Please enter a number (%.2f - %.2f).\n",
                   min_val, max_val);
            continue;
        }

        errno = 0;
        parsed = strtod(buffer, &endptr);
        if (errno == ERANGE || !isfinite(parsed) || endptr == buffer || *endptr != '\0') {
            printf("  [!] Invalid number. Please enter a valid score (%.2f - %.2f).\n",
                   min_val, max_val);
            continue;
        }

        if (parsed < (double)min_val || parsed > (double)max_val) {
            printf("  [!] Out of range. Please enter a score between %.2f and %.2f.\n",
                   min_val, max_val);
            continue;
        }

        *out_value = (float)parsed;
        return 1;
    }
}

int read_yes_no(const char *prompt, int *out_yes) {
    char buffer[16];

    for (;;) {
        int status = read_line(prompt, buffer, sizeof(buffer));
        if (status == 0) {
            return 0;
        }
        if (status == -1) {
            printf("  [!] Please enter 'y' or 'n'.\n");
            continue;
        }

        trim_whitespace(buffer);
        if (equals_ignore_case(buffer, "y") || equals_ignore_case(buffer, "yes")) {
            *out_yes = 1;
            return 1;
        }
        if (equals_ignore_case(buffer, "n") || equals_ignore_case(buffer, "no")) {
            *out_yes = 0;
            return 1;
        }

        printf("  [!] Invalid choice. Please enter 'y' (yes) or 'n' (no).\n");
    }
}

void pause_for_enter(void) {
    char buffer[8];
    printf("\nPress Enter to continue...");
    fflush(stdout);
    (void)read_line(NULL, buffer, sizeof(buffer));
}

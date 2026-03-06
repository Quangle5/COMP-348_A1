#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

#include "xlat.h"

static void print_usage(const char *progname) {
    fprintf(stderr, "Usage: %s <mode> <parameter> <input_file>\n", progname);
    fprintf(stderr, "Modes: caesar | xor | dict\n");
    fprintf(stderr, "caesar: <parameter> is a non-zero integer shift\n");
    fprintf(stderr, "xor: <parameter> is an integer key\n");
    fprintf(stderr, "dict: <parameter> is a dictionary filename\n");
}

/* simple case-insensitive equality (portable) */
static int equals_ignore_case(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

/* safer integer parsing than atoi()
 * returns 0 on success, non-zero on error
 */
static int parse_int(const char *s, int *out_value) {
    char *endptr = NULL;
    long value;

    if (s == NULL || *s == '\0' || out_value == NULL) {
        return 1;
    }

    value = strtol(s, &endptr, 10);

    /* no digits found */
    if (endptr == s) {
        return 2;
    }

    /* extra garbage after number */
    if (*endptr != '\0') {
        return 3;
    }

    /* basic range check for int (portable enough for this assignment) */
    if (value < INT_MIN || value > INT_MAX) {
        return 4;
    }

    *out_value = (int)value;
    return 0;
}

int main(int argc, char *argv[]) {
    const char *mode;
    const char *param_str;
    const char *input_filename;

    int key;
    FILE *input_file;
    int status;
    int parse_status;

    if (argc != 4) {
        print_usage(argv[0]);
        return 1;
    }

    mode = argv[1];
    param_str = argv[2];
    input_filename = argv[3];

    parse_status = parse_int(param_str, &key);
    if (parse_status != 0) {
        fprintf(stderr, "Error: invalid integer parameter '%s'.\n", param_str);
        return 2;
    }

    input_file = fopen(input_filename, "r");
    if (input_file == NULL) {
        fprintf(stderr, "Error: could not open input file '%s'.\n", input_filename);
        return 3;
    }

    if (equals_ignore_case(mode, "caesar")) {
        if (key == 0) {
            fprintf(stderr, "Error: Caesar key cannot be 0.\n");
            fclose(input_file);
            return 4;
        }
        status = apply_caesar_stream(input_file, key);
    } else if (equals_ignore_case(mode, "xor")) {
        /* For xor, key 0 is not explicitly forbidden in the same way as Caesar.
           It simply leaves characters unchanged (since c ^ 0 == c). */
        status = apply_xor_stream(input_file, key);
    } else {
        fprintf(stderr, "Error: unsupported mode '%s'.\n", mode);
        fclose(input_file);
        return 5;
    }

    if (fclose(input_file) != 0) {
        fprintf(stderr, "Error: failed to close input file.\n");
        return 6;
    }

    if (status != 0) {
        fprintf(stderr, "Error: transformation failed (code %d).\n", status);
        return 7;
    }

    return 0;
}
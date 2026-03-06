#ifndef XLAT_H
#define XLAT_H

#include <stdio.h>


/* Method 1: Caesar */
/* Transforms one character using Caesar rules:
 * - A-Z wraps in 26
 * - a-z wraps in 26
 * - 0-9 wraps in 10
 * - others unchanged
 */
char caesar_char(char c, int key);
/* Reads from input stream, writes transformed output to stdout.
 * Returns 0 on success, non-zero on error.
 */
int apply_caesar_stream(FILE *input, int key);

/* Method 2: XOR mode */
char xor_char(char c, int key);
int apply_xor_stream(FILE *input, int key);

#endif
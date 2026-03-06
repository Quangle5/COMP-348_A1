#include "xlat.h"

/* Normalize n into range [0, mod-1], even when n is negative */
static int positive_mod(int n, int mod) {
    int r = n % mod;
    if (r < 0) {
        r += mod;
    }
    return r;
}

/* =========================
 * Method 1: Caesar
 * ========================= */
char caesar_char(char c, int key) {
    int shift26 = positive_mod(key, 26);
    int shift10 = positive_mod(key, 10);

    /* Uppercase letters */
    if (c >= 'A' && c <= 'Z') {
        return (char)('A' + ((c - 'A' + shift26) % 26));
    }

    /* Lowercase letters */
    if (c >= 'a' && c <= 'z') {
        return (char)('a' + ((c - 'a' + shift26) % 26));
    }

    /* Digits */
    if (c >= '0' && c <= '9') {
        return (char)('0' + ((c - '0' + shift10) % 10));
    }

    /* Everything else stays unchanged */
    return c;
}

int apply_caesar_stream(FILE *input, int key) {
    int input_byte;

    if (input == NULL) {
        return 1;
    }

    while ((input_byte = fgetc(input)) != EOF) {
        char char_out = caesar_char((char)input_byte, key);
        if (fputc(char_out, stdout) == EOF) {
            return 2; /* stdout write error */
        }
    }

    if (ferror(input)) {
        return 3; /* input read error */
    }

    return 0;
}

/* =========================
 * Method 2: XOR
 * ========================= */

/* Assignment rule:
 * - XOR each input character with the key
 * - If XOR result is printable ASCII 33..126, output XOR result
 * - Otherwise, leave original character unchanged
 */
char xor_char(char c, int key) {
    unsigned char original = (unsigned char)c;
    unsigned char xor_key = (unsigned char)key;
    unsigned char x = (unsigned char)(original ^ xor_key);

    if (x >= 33 && x <= 126) {
        return (char)x;
    }

    return c;
}

/* Similar to apply_caesar_stream, but for XOR mode */
int apply_xor_stream(FILE *input, int key) {
    int input_byte;

    if (input == NULL) {
        return 1;
    }

    while ((input_byte = fgetc(input)) != EOF) {
        char char_out = xor_char((char)input_byte, key);
        if (fputc(char_out, stdout) == EOF) {
            return 2; /* stdout write error */
        }
    }

    if (ferror(input)) {
        return 3; /* input read error */
    }

    return 0;
}
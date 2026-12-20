#ifndef CODEC_H
#define CODEC_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

enum mode { ENCODE, DECODE };

static int hex_value(int ch) {
    if (ch >= '0' && ch <= '9') return ch - '0';
    if (ch >= 'A' && ch <= 'F') return ch - 'A' + 10;
    if (ch >= 'a' && ch <= 'f') return ch - 'a' + 10;
    return -1;
}

/* Read one byte and leave the following separator in *next. */
static int read_byte(enum mode mode, int *next) {
    int ch = getchar();
    if (ch == EOF || ch == '\n') return -1;

    *next = getchar();
    if (mode == ENCODE) return ch;

    int value = hex_value(ch);
    if (value < 0) return -1;
    int second = hex_value(*next);
    if (second >= 0) {
        value = value * 16 + second;
        *next = getchar();
    }
    return value;
}

static int read_message(enum mode mode, unsigned char **bytes, size_t *length) {
    size_t capacity = 0;
    for (;;) {
        int next;
        int value = read_byte(mode, &next);
        if (value < 0) return 0;

        if (next == '\r') {
            next = getchar();
            if (next != '\n') return 0;
        }
        if (next != ' ' && next != '\n' && next != EOF) return 0;

        /* The original decoder treats a line feed as an end marker. */
        if (mode == DECODE && value == '\n') return next != ' ' && !ferror(stdin);

        if (*length == capacity) {
            if (capacity > SIZE_MAX / 2) return 0;
            capacity = capacity ? 2 * capacity : 64;
            unsigned char *larger = realloc(*bytes, capacity);
            if (!larger) return 0;
            *bytes = larger;
        }
        (*bytes)[(*length)++] = (unsigned char)value;
        if (next != ' ') return !ferror(stdin);
    }
}

static int convert(enum mode mode) {
    unsigned char *bytes = NULL;
    size_t length = 0;

    /* Validate the whole message before writing anything to stdout. */
    if (!read_message(mode, &bytes, &length)) {
        free(bytes);
        puts("n/a");
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < length; ++i) {
        if (i) putchar(' ');
        if (mode == ENCODE) {
            printf("%02X", (unsigned int)bytes[i]);
        } else {
            putchar(bytes[i]);
        }
    }
    putchar('\n');
    free(bytes);
    return EXIT_SUCCESS;
}

#endif

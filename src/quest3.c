#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

enum { MAX_INDEX = 92 };

static int read_index(void) {
    int ch = getchar();
    while (ch == ' ' || ch == '\t') ch = getchar();
    if (ch == '+') ch = getchar();
    if (!isdigit(ch)) return -1;

    int index = 0;
    while (isdigit(ch)) {
        index = 10 * index + (ch - '0');
        if (index > MAX_INDEX) return -1;
        ch = getchar();
    }

    while (ch == ' ' || ch == '\t' || ch == '\r') ch = getchar();
    if ((ch != '\n' && ch != EOF) || ferror(stdin)) return -1;
    return index;
}

static long long fibonacci(int index) {
    if (index == 0) return 0;

    long long previous = 0, current = 1;
    /* Stop at F(index). F(93) would overflow a signed 64-bit integer. */
    for (int i = 2; i <= index; ++i) {
        long long next = previous + current;
        previous = current;
        current = next;
    }
    return current;
}

int main(void) {
    int index = read_index();
    if (index < 0) {
        puts("n/a");
        return EXIT_FAILURE;
    }
    printf("%lld\n", fibonacci(index));
    return EXIT_SUCCESS;
}

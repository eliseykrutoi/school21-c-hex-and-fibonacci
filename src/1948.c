#include <stdio.h>

void coder(void) {
    int error = 0, done = 0;
    int first = 1;
    char letter;
    char separator;
    unsigned int hex_digit;
    while (!error && !done) {
        if (scanf("%X", &hex_digit) != 1) {
            error = 1;
        } else {
            letter = (char)hex_digit;
            if (letter == '\n') {
                done = 1;
            } else {
                if (scanf("%c", &separator) != 1) {
                    error = 1;
                } else if (separator != ' ' && separator != '\n') {
                    error = 1;
                } else if (separator == '\n') {
                    done = 1;
                }
                if (!error) {
                    if (!first) {
                        printf(" ");
                    }
                    printf("%c", letter);
                    first = 0;
                }
            }
        }
    }
    if (error) {
        printf("n/a\n");
    }
}

int main() {
    coder();
    return 0;
}

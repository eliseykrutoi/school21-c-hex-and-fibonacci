#include <string.h>

#include "codec.h"

int main(int argc, char *argv[]) {
    if (argc == 2) {
        if (strcmp(argv[1], "0") == 0) return convert(ENCODE);
        if (strcmp(argv[1], "1") == 0) return convert(DECODE);
    }
    puts("n/a");
    return EXIT_FAILURE;
}

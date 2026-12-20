# Hexadecimal Encoding and Fibonacci in C

**School 21 Intensive · D03T03 · Elisei Lebedev**

This project brings together three small C programs I wrote during the School 21 intensive. Two work with bytes and their hexadecimal representation. The third computes Fibonacci numbers iteratively.

[Browse the original solutions](https://github.com/eliseykrutoi/school21-c-hex-and-fibonacci/tree/30cf90a262c04c75180d1f1900df7c240cff74cb/src) · [See the current source](https://github.com/eliseykrutoi/school21-c-hex-and-fibonacci/tree/main/src)

## What changed

| Program | Focus of the revision |
| --- | --- |
| [1948.c](./src/1948.c) | Check each hexadecimal value before converting it to a byte. A malformed message no longer leaves a partial result on screen. |
| [char_decode.c](./src/char_decode.c) | Check the entire mode argument and reuse the same decoder as `1948.c`. |
| [quest3.c](./src/quest3.c) | Stop the Fibonacci loop at the requested term and validate the index before the calculation. |

### A correct answer can hide an overflow

The original Fibonacci loop kept two consecutive terms. By the time the first variable held the requested number, the second already held the next one. At the upper end of the signed 64-bit range, that extra addition overflowed even though the program printed the correct answer.

Clang’s UndefinedBehaviorSanitizer caught the overflow. The revised loop keeps the previous and current terms, so it never needs to calculate the next term just to return the current one.

### Checking a message before printing it

The original decoders printed each byte as soon as they read it. An error near the end of the line left the beginning of the message mixed with an error indicator. The [shared conversion code](./src/codec.h) now buffers the bytes until it has checked the entire line. This uses memory proportional to the message length.

## Build and run

Use a C11 compiler such as Clang or GCC and GNU Make. From the repository root, run `make` and choose a command below. Each program reads one line from standard input.

| Command | Purpose |
| --- | --- |
| `./build/1948` | Decode hexadecimal bytes |
| `./build/char_decode 0` | Encode characters as hexadecimal bytes |
| `./build/char_decode 1` | Decode hexadecimal bytes |
| `./build/quest3` | Calculate a Fibonacci number |

The conversion tools work with individual bytes. A multibyte UTF-8 character can span several bytes.

Run `make clean` to remove the compiled programs.

## Verification

The revised programs passed 208 local checks in both a standard build and a Clang build with AddressSanitizer and UndefinedBehaviorSanitizer. The checks covered every supported Fibonacci index, invalid arguments, malformed input, buffer growth and round trips through both decoders.

[Previous project · C Fundamentals](https://github.com/eliseykrutoi/school21-c-fundamentals)

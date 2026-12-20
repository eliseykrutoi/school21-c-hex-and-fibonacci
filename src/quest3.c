#include <stdio.h>

long long fibonachi_finder() {
    long long checkable_digit, middle;
    long long fibonachi_first = 0, fibonachi_second = 1;
    int error = 0, place = 0;
    char check;
    long long result = -1; /*по умолчанию считаем что неправильно*/

    if (scanf("%lld%c", &checkable_digit, &check) != 2 || check != '\n' ||
        checkable_digit < 0 || checkable_digit > 92) {
        /*проверяем на корректность ввода, т, е выводится маркер ошибки*/
        error = 1;
    }

    if (error) {
        printf("n/a\n"); /*если есть маркер ошибки то выводит ошибку*/
    } else {
        while (place < checkable_digit) { /*пока положение цифры в ряде фибонначи меньше вводимого значения*/
            middle = fibonachi_first + fibonachi_second; /*переменная сохраняющая сумму предыдущих двух цифр, по сути является третьей в ряде из трех*/
            fibonachi_first = fibonachi_second; /*первому числу присваивается значение следующего*/
            fibonachi_second = middle; /*второму числу присваивается значение третьего*/
            place++;
        }
        result = fibonachi_first; /*в результате получаем посчитанное число*/
    }
    return result;
}

int main() {
    long long digit = fibonachi_finder();
    if (digit != -1) {
        printf("%lld\n", digit);
    }
    return 0;
}

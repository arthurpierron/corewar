/*
** EPITECH PROJECT, 2024
** mini_printf
** File description:
** mini_project
*/

#include "my.h"
#include <stdarg.h>

void after_percent(const char *format, int i, va_list ap)
{
    int d;
    char c;
    char *s;

    if (format[i] == 'd' || format[i] == 'i') {
        d = va_arg(ap, int);
        my_put_nbr(d);
    }
    if (format[i] == 's') {
        s = va_arg(ap, char *);
        my_putstr(s);
    }
    if (format[i] == 'c') {
        c = (char) va_arg(ap, int);
        my_putchar(c);
    }
    if (format[i] == '%')
        my_putchar('%');
}

int mini_printf(const char *format, ...)
{
    va_list ap;
    int i = 0;

    va_start(ap, format);
    for (; i < my_strlen(format); i++) {
        if (format[i] == '%') {
            i++;
            after_percent(format, i, ap);
        } else
            my_putchar(format[i]);
    }
    va_end(ap);
    return 0;
}

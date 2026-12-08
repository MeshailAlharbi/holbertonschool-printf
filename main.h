#ifndef MAIN_H
#define MAIN_H

#include <stdarg.h>

int _putchar(char c);
int print_str(char *s);
int print_spec(char spec, va_list *args);
int _printf(const char *format, ...);
int print_int(int n);
#endif /* MAIN_H */

#include <stddef.h>
#include "main.h"

/**
 * _printf - produces output according to a format
 * @format: the format string
 *
 * Return: the number of characters printed, or -1 on error
 */
int _printf(const char *format, ...)
{
	va_list args;
	int i, count = 0;

	if (format == NULL)
		return (-1);

	va_start(args, format);
	for (i = 0; format[i] != '\0'; i++)
	{
		if (format[i] != '%')
		{
			count += _putchar(format[i]);
			continue;
		}
		i++;
		if (format[i] == '\0')
		{
			va_end(args);
			return (-1);
		}
		count += print_spec(format[i], &args);
	}
	va_end(args);

	return (count);
}

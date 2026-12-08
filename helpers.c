#include <stddef.h>
#include "main.h"

/**
 * print_str - prints a string
 * @s: the string to print
 *
 * Return: the number of characters printed
 */
int print_str(char *s)
{
	int count = 0;

	if (s == NULL)
		s = "(null)";

	while (s[count] != '\0')
	{
		_putchar(s[count]);
		count++;
	}

	return (count);
}

/**
 * print_spec - prints the argument for a conversion specifier
 * @spec: the conversion specifier character
 * @args: pointer to the list of arguments
 *
 * Return: the number of characters printed
 */
int print_spec(char spec, va_list *args)
{
	if (spec == 'c')
		return (_putchar(va_arg(*args, int)));
	if (spec == 's')
		return (print_str(va_arg(*args, char *)));
	if (spec == '%')
		return (_putchar('%'));
	if (spec == 'd' || spec == 'i')
		return (print_int(va_arg(*args, int)));


	_putchar('%');
	_putchar(spec);

	return (2);
}

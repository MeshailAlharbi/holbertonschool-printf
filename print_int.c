
#include "main.h"

/**
 * print_int - Prints a signed integer
 * @n: The integer to print
 *
 * Return: Number of characters printed
 */
int print_int(int n)
{
	unsigned int num;
	int count = 0;

	if (n < 0)
	{
		count += _putchar('-');
		num = 0U - (unsigned int)n;
	}
	else
		num = (unsigned int)n;

	if (num / 10)
		count += print_int(num / 10);

	count += _putchar((num % 10) + '0');

	return (count);
}


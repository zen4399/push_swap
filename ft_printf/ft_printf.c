/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: izen <izen@student.42tokyo.jp>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/05 20:31:34 by izen              #+#    #+#             */
/*   Updated: 2025/06/07 21:14:44 by izen             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	handle_conversion(const char **fmt, va_list *args)
{
	int	printed;

	printed = 0;
	(*fmt)++;
	if (**fmt == 'c')
		printed += ft_putchar((char)va_arg(*args, int));
	else if (**fmt == 's')
		printed += ft_putstr(va_arg(*args, char *));
	else if (**fmt == 'd' || **fmt == 'i')
		printed += ft_putnbr(va_arg(*args, int));
	else if (**fmt == 'p')
		printed += ft_putptr(va_arg(*args, void *));
	else if (**fmt == 'u')
		printed += ft_putunbr(va_arg(*args, unsigned int));
	else if (**fmt == 'x')
		printed += ft_puthex(va_arg(*args, unsigned int), 0);
	else if (**fmt == 'X')
		printed += ft_puthex(va_arg(*args, unsigned int), 1);
	else
	{
		write(1, *fmt, 1);
		printed++;
	}
	return (printed);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		total;

	total = 0;
	va_start(args, format);
	while (*format)
	{
		if (*format == '%')
			total += handle_conversion(&format, &args);
		else
		{
			write(1, format, 1);
			total++;
		}
		if (*format)
			format++;
	}
	va_end(args);
	return (total);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_puthex.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: izen <izen@student.42tokyo.jp>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/07 21:29:17 by izen              #+#    #+#             */
/*   Updated: 2025/06/07 21:35:58 by izen             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_puthex(unsigned int n, int upper)
{
	int		len;
	char	*hex;

	len = 0;
	if (upper)
		hex = "0123456789ABCDEF";
	else
		hex = "0123456789abcdef";
	if (n >= 16)
	{
		len += ft_puthex(n / 16, upper);
	}
	len += ft_putchar(hex[n % 16]);
	return (len);
}

int	ft_putptr(void *ptr)
{
	int	len;

	len = 0;
	if (!ptr)
		return (ft_putstr("(nil)"));
	len = ft_putstr("0x");
	len += ft_puthex_ptr((uintptr_t)ptr, 0);
	return (len);
}

int	ft_puthex_ptr(uintptr_t n, int upper)
{
	int		len;
	char	*hex;

	len = 0;
	if (upper)
		hex = "0123456789ABCDEF";
	else
		hex = "0123456789abcdef";
	if (n >= 16)
	{
		len += ft_puthex_ptr(n / 16, upper);
	}
	len += ft_putchar(hex[n % 16]);
	return (len);
}

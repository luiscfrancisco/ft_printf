/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lufranci <lufranci@student.42luanda.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/24 16:12:06 by lufranci          #+#    #+#             */
/*   Updated: 2026/08/24 19:29:45 by lufranci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

static int	ft_putnbr_unsigned(unsigned int n, int fd)
{
	int	conta;

	conta = 0;
	if (n >= 10)
		conta += ft_putnbr_unsigned(n / 10, fd);
	ft_putchar_fd((n % 10) + '0', fd);
	conta++;
	return (conta);
}

static int	ft_format(va_list args, char c)
{
	int	conta;

	conta = 0;
	if (c == 'c')
		conta += ft_putchar_fd(va_arg(args, int), 1);
	else if (c == 's')
		conta += ft_putstr_fd(va_arg(args, char *), 1);
	else if (c == 'd' || c == 'i')
		conta += ft_putnbr_fd(va_arg(args, int), 1);
	else if (c == 'u')
		conta += ft_putnbr_unsigned(va_arg(args, unsigned int), 1);
	else if (c == 'x' || c == 'X')
		conta += ft_print_hex(va_arg(args, unsigned int), c);
	else if (c == 'p')
		conta += ft_print_ptr(va_arg(args, void *));
	else if (c == '%')
		conta += ft_putchar_fd('%', 1);
	return (conta);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		i;
	int		conta;

	i = 0;
	conta = 0;
	va_start(args, format);
	while (format[i])
	{
		if (format[i] == '%')
		{
			i++;
			conta += ft_format(args, format[i]);
		}
		else
		{
			ft_putchar_fd(format[i], 1);
			conta++;
		}
		i++;
	}
	va_end(args);
	return (conta);
}

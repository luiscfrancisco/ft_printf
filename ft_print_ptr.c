/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_ptr.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lufranci <lufranci@student.42luanda.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/24 15:23:42 by lufranci          #+#    #+#             */
/*   Updated: 2026/08/24 16:01:54 by lufranci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

static int	ft_put_hex(unsigned long long n)
{
	int		count;
	char	*base;

	base = "0123456789abcdef";
	count = 0;
	if (n >= 16)
		count += ft_put_hex(n / 16);
	count += write(1, &base[n % 16], 1);
	return (count);
}

int	ft_print_ptr(void *ptr)
{
	int					count;
	unsigned long long	address;

	count = 0;
	if (!ptr)
	{
		count += write(1, "(nil)", 5);
		return (count);
	}
	count += write(1, "0x", 2);
	address = (unsigned long long)ptr;
	count += ft_put_hex(address);
	return (count);
}

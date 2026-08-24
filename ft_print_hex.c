/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_hex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lufranci <lufranci@student.42luanda.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/24 09:48:21 by lufranci          #+#    #+#             */
/*   Updated: 2026/08/24 16:08:48 by lufranci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

int	ft_print_hex(unsigned int n, char format)
{
	char	*hex;
	int		conta;

	if (format == 'X')
		hex = "0123456789ABCDEF";
	else
		hex = "0123456789abcdef";
	conta = 0;
	if (n >= 16)
		conta += ft_print_hex(n / 16, format);
	conta += write(1, &hex[n % 16], 1);
	return (conta);
}

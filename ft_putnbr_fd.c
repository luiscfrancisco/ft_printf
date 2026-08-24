/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lufranci <lufranci@student.42luanda.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/24 08:39:35 by lufranci          #+#    #+#             */
/*   Updated: 2026/08/24 09:14:14 by lufranci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

int	ft_putnbr_fd(int n, int fd)
{
	long	nb;
	int		conta;

	nb = n;
	conta = 0;
	if (nb < 0)
	{
		ft_putchar_fd('-', fd);
		conta++;
		nb = -nb;
	}
	if (nb > 9)
		conta += ft_putnbr_fd(nb / 10, fd);
	ft_putchar_fd((nb % 10) + '0', fd);
	conta++;
	return (conta);
}

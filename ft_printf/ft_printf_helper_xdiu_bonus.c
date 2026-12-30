/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_helper_diu%.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shur <shur@42berlin.de>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 21:44:48 by shur              #+#    #+#             */
/*   Updated: 2026/12/16 18:21:45 by shur             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

int	print_x(unsigned long x, int large)
{
	int	count;

	count = 0;
	if (x > 15)
	{
		count += print_x(x / 16, large);
		print_fsthex(x, large);
		count += 1;
	}
	else
	{
		print_fsthex(x, large);
		count += 1;
	}
	return (count);
}

int	print_u(unsigned int d)
{
	int	count;

	count = 0;
	if (d > 9)
	{
		count += print_u(d / 10);
		ft_putchar_fd("0123456789"[d % 10], 1);
		count += 1;
	}
	else
	{
		ft_putchar_fd("0123456789"[d % 10], 1);
		count += 1;
	}
	return (count);
}

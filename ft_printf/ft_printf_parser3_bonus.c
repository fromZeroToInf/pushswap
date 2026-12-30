/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_parser3.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shur <shur@42berlin.de>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 00:02:24 by shur              #+#    #+#             */
/*   Updated: 2026/12/14 00:02:27 by shur             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

int	ft_max(int a, int b)
{
	if (a >= b)
		return (a);
	return (b);
}

long	ft_abs(long val)
{
	if (val < 0)
		return (-val);
	return (val);
}

int	ft_write_x_times(char c, int times)
{
	int	len;

	len = times;
	while (times)
	{
		write(1, &c, 1);
		times--;
	}
	return (len);
}

int	len_number(unsigned long num, int base)
{
	int	len;

	len = 0;
	if (num == 0)
		return (1);
	while (num)
	{
		num /= base;
		len++;
	}
	return (len);
}

int	len_prefix(unsigned long abs_val, int negative, t_parse_rules *t)
{
	if (negative)
		return (1);
	else if (t->sign)
		return (1);
	else if (t->hash)
	{
		if (abs_val > 0)
			return (2);
		else
			return (0);
	}
	else if (t->whitespace)
		return (1);
	else if (t->type == 'p')
		return (2);
	return (0);
}

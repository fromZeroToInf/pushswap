/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_parser5.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shur <shur@42berlin.de>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 05:22:01 by shur              #+#    #+#             */
/*   Updated: 2026/12/16 17:07:14 by shur             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

int	print_prefix(unsigned long abs_val, int negative, t_parse_rules *t)
{
	if (negative)
		return (write(1, "-", 1));
	if (t->sign)
		return (write(1, "+", 1));
	if (t->whitespace)
		return (write(1, " ", 1));
	if (t->hash && abs_val != 0 && t->type == 'x')
		return (write(1, "0x", 2));
	if (t->hash && abs_val != 0 && t->type == 'X')
		return (write(1, "0X", 2));
	if (t->type == 'p')
		return (write(1, "0x", 2));
	return (0);
}

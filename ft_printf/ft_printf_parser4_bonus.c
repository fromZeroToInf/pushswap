/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_parser4.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shur <shur@42berlin.de>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 00:07:24 by shur              #+#    #+#             */
/*   Updated: 2026/12/16 17:08:29 by shur             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

int	get_base(t_parse_rules *t)
{
	if (t->type == 'x' || t->type == 'X' || t->type == 'p')
		return (16);
	else
		return (10);
}

int	get_pad_width(unsigned long abs_val, int negative, t_parse_rules *t)
{
	int	pad_width;
	int	number_len;

	number_len = len_number(abs_val, get_base(t));
	if (t->precision == 0 && abs_val == 0)
		number_len = 0;
	pad_width = ft_max(0, t->width
			- ft_max(t->precision, number_len)
			- len_prefix(abs_val, negative, t));
	return (pad_width);
}

int	get_precision(unsigned long abs_val, t_parse_rules *t)
{
	return (ft_max(0, t->precision - len_number(abs_val, get_base(t))));
}

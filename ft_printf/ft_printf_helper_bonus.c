/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_helper.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shur <shur@42berlin.de>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 06:02:15 by shur              #+#    #+#             */
/*   Updated: 2026/12/16 17:09:38 by shur             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

int	printf_number(unsigned long abs_val, t_parse_rules *t)
{
	int	count;

	count = 0;
	if (t->precision == 0 && abs_val == 0)
		return (0);
	if (t->type == 'd' || t->type == 'i' || t->type == 'u')
		count += print_u((unsigned int)abs_val);
	else if (t->type == 'x' || t->type == 'p')
		count += print_x(abs_val, 0);
	else if (t->type == 'X')
		count += print_x(abs_val, 1);
	return (count);
}

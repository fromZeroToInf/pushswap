/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_read_fmt.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shur <shur@42berlin.de>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 10:09:30 by shur              #+#    #+#             */
/*   Updated: 2026/12/16 10:09:56 by shur             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

const char	*read_fmt(const char *fmt, t_parse_rules *t)
{
	fmt = parse_percent(fmt, t);
	if (t->percent)
		return (fmt);
	fmt = parse_flags(fmt, t);
	fmt = parse_number(fmt, t, 'w');
	fmt = parse_precision(fmt, t);
	fmt = parse_type(fmt, t);
	return (fmt);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_parser1.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shur <shur@42berlin.de>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 23:40:18 by shur              #+#    #+#             */
/*   Updated: 2026/12/12 18:10:31 by shur             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

const char	*parse_percent(const char *fmt, t_parse_rules *t)
{
	if (*fmt == '%')
	{
		++fmt;
		if (*fmt == '%')
		{
			write_parse_rules(t, 1, '%');
			++fmt;
		}
	}
	return (fmt);
}

const char	*parse_flags(const char *fmt, t_parse_rules *t)
{
	int	flag;

	flag = in_set(*fmt, "#+- 0");
	while (flag)
	{
		write_parse_rules(t, 1, *fmt);
		flag = in_set(*(++fmt), "#+- 0");
	}
	return (fmt);
}

const char	*parse_number(const char *fmt, t_parse_rules *t, int state)
{
	int		len;
	int		parsed_num;

	len = 0;
	while (ft_isdigit(fmt[len]))
		len++;
	if (len > 0)
	{
		parsed_num = ft_atoi_printf(fmt);
		write_parse_rules(t, parsed_num, state);
	}
	return (&fmt[len]);
}

const char	*parse_precision(const char *fmt, t_parse_rules *t)
{
	if (*fmt == '.')
	{
		fmt++;
		t->precision = 0;
		fmt = parse_number(fmt, t, '.');
	}
	return (fmt);
}

const char	*parse_type(const char *fmt, t_parse_rules *t)
{
	int	type;

	type = in_set(*fmt, "cspdiuxX");
	if (type)
		write_parse_rules(t, type, type);
	else
		write_parse_rules(t, 1, 'e');
	if (*fmt != 0)
		fmt++;
	return (fmt);
}

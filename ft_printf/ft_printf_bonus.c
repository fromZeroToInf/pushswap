/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shur <shur@42berlin.de>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 07:28:40 by shur              #+#    #+#             */
/*   Updated: 2026/12/16 18:27:22 by shur             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static int	print_fmt(const char **format, va_list *args)
{
	t_parse_rules	*t;
	const char		*start;
	int				count;

	count = 0;
	t = create_t_parse_rules();
	if (!t)
		return (-1);
	start = *format;
	*format = read_fmt(*format, t);
	if (t->error)
		count += write(1, start, *format - start);
	else
	{
		parse_rule_cleaner(t);
		count += type_dispatcher(t, args);
	}
	free(t);
	return (count);
}

int	ft_printf(const char *format, ...)
{
	va_list			args;
	int				count;
	int				res;

	count = 0;
	va_start(args, format);
	while (*format && count >= 0)
	{
		if (*format != '%')
			res = write(1, format++, 1);
		else
			res = print_fmt(&format, &args);
		if (res < 0)
			count = -1;
		else
			count += res;
	}
	va_end(args);
	return (count);
}

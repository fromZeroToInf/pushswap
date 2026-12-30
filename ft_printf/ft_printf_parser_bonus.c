/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_parser.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shur <shur@42berlin.de>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 09:30:49 by shur              #+#    #+#             */
/*   Updated: 2026/12/17 11:52:49 by shur             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"
#include "libft/libft.h"

void	parse_rule_cleaner(t_parse_rules *t)
{
	if (t->whitespace && t->sign)
		t->whitespace = 0;
	if (t->left_side && t->fill_zero)
		t->fill_zero = 0;
	if (t->precision >= 0 && in_set(t->type, "diuxX"))
		t->fill_zero = 0;
	if (t->whitespace && !in_set(t->type, "di"))
		t->whitespace = 0;
	if (t->precision >= 0 && !in_set(t->type, "diuxXs"))
		t->precision = -1;
	if (t->hash && !in_set(t->type, "xX"))
		t->hash = 0;
	if (t->sign && !in_set(t->type, "di"))
		t->sign = 0;
	if (t->fill_zero && !in_set(t->type, "diuxX"))
		t->fill_zero = 0;
}

int	args_processor_num(unsigned long abs_val, int negative, t_parse_rules *t)
{
	int	pad;
	int	count;

	count = 0;
	pad = get_pad_width(abs_val, negative, t);
	if (!t->left_side && !t->fill_zero)
		count += ft_write_x_times(' ', pad);
	count += print_prefix(abs_val, negative, t);
	if (t->fill_zero)
		count += ft_write_x_times('0', pad);
	count += ft_write_x_times('0', get_precision(abs_val, t));
	count += printf_number(abs_val, t);
	if (t->left_side)
		count += ft_write_x_times(' ', pad);
	return (count);
}

int	write_text(t_parse_rules *t, char *str, int len)
{
	int	pad;
	int	count;

	count = 0;
	pad = ft_max(0, t->width - len);
	if (!(t->left_side))
		count += ft_write_x_times(' ', pad);
	write(1, str, len);
	count += len;
	if (t->left_side)
		count += ft_write_x_times(' ', pad);
	return (count);
}

int	args_processor_text(t_parse_rules *t, va_list *args)
{
	unsigned char	chr;
	const char		*str;
	int				len;

	if (t->type == 'c')
	{
		chr = va_arg(*args, int);
		str = (const char *) &chr;
		len = 1;
	}
	else
	{
		str = va_arg(*args, char *);
		if (!str && t->precision >= 0 && t->precision < 6)
			str = "";
		else if (!str)
			str = "(null)";
		len = ft_strlen(str);
		if (t->precision >= 0 && t->precision < len)
			len = t->precision;
	}
	return (write_text(t, (char *) str, len));
}

int	type_dispatcher(t_parse_rules *t, va_list *args)
{
	long	val;
	void	*ptr;

	if (t->error)
		return (0);
	if (t->percent)
		return (write_text(t, "%", 1));
	if (t->type == 'd' || t->type == 'i')
	{
		val = va_arg(*args, int);
		return (args_processor_num(ft_abs(val), is_negative(val), t));
	}
	if (t->type == 'u' || t->type == 'x' || t->type == 'X')
		return (args_processor_num(va_arg(*args, unsigned int), 0, t));
	if (t->type == 'p')
	{
		ptr = va_arg(*args, void *);
		if (!ptr)
			return (write_text(t, "(nil)", 5));
		return (args_processor_num((unsigned long)ptr, 0, t));
	}
	return (args_processor_text(t, args));
}

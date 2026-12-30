/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libftprintf.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shur <shur@42berlin.de>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 15:05:11 by shur              #+#    #+#             */
/*   Updated: 2026/12/16 18:26:04 by shur             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_BONUS_H
# define FT_PRINTF_BONUS_H
# include "libft/libft.h"
# include <stdarg.h>
# include <stddef.h>

typedef struct s_struct
{
	int	fill_zero;
	int	hash;
	int	left_side;
	int	precision;
	int	sign;
	int	type;
	int	width;
	int	whitespace;
	int	error;
	int	percent;
}				t_parse_rules;

int					print_x(unsigned long x, int large);
int					print_u(unsigned int d);
void				print_fsthex(unsigned int x, int large);

const char			*read_fmt(const char *fmt, t_parse_rules *t);
const char			*parse_percent(const char *fmt, t_parse_rules *t);
const char			*parse_flags(const char *fmt, t_parse_rules *t);
const char			*parse_number(const char *fmt, t_parse_rules *t, int state);
const char			*parse_precision(const char *fmt, t_parse_rules *t);
const char			*parse_type(const char *fmt, t_parse_rules *t);
void				write_parse_rules(t_parse_rules *t, int num, int state);
t_parse_rules		*create_t_parse_rules(void);
int					in_set(char c, char *set);
int					ft_atoi_printf(const char *nptr);
void				parse_rule_cleaner(t_parse_rules *t);
int					is_negative(long val);
int					args_processor_num(unsigned long abs_val, int negative,
						t_parse_rules *t);
long				ft_abs(long val);
int					type_dispatcher(t_parse_rules *t, va_list *args);
int					ft_max(int a, int b);
int					ft_write_x_times(char c, int times);
int					len_number(unsigned long num, int base);
int					len_prefix(unsigned long abs_val, int negative,
						t_parse_rules *t);
int					get_base(t_parse_rules *t);
int					get_precision(unsigned long abs_val, t_parse_rules *t);
int					get_pad_width(unsigned long abs_val,
						int negative, t_parse_rules *t);
int					print_prefix(unsigned long abs_val,
						int negative, t_parse_rules *t);
int					printf_number(unsigned long abs_val, t_parse_rules *t);
int					write_text(t_parse_rules *t, char *str, int len);
int					args_processor_text(t_parse_rules *t, va_list *args);
int					ft_printf(const char *format, ...);
#endif

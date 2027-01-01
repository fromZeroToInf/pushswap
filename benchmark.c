/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   benchmark.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stikhomi <stikhomi@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2027/01/01 11:31:15 by stikhomi          #+#    #+#             */
/*   Updated: 2027/01/01 18:22:31 by stikhomi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include "push_swap.h"

static void	print_op_name_padded(t_op op, int fd, const char *prefix)
{
	const char	*names[OP_COUNT];

	names[SA] = " SA";
	names[SB] = " SB";
	names[SS] = " SS";
	names[PA] = " PA";
	names[PB] = " PB";
	names[RA] = " RA";
	names[RB] = " RB";
	names[RR] = " RR";
	names[RRA] = "RRA";
	names[RRB] = "RRB";
	names[RRR] = "RRR";
	write(fd, prefix, ft_strlen(prefix));
	write(fd, names[op], 3);
}

static void	print_op_counts(t_ps *ps, int fd, const char *prefix)
{
	int	op;
	int	total;

	op = 0;
	total = 0;
	while (op < OP_COUNT)
	{
		total += ps->op_count[op];
		op++;
	}
	write(fd, prefix, ft_strlen(prefix));
	write(fd, "total_ops: ", 11);
	ft_putnbr_fd(total, fd);
	write(fd, "\n", 1);
	op = 0;
	while (op < OP_COUNT)
	{
		print_op_name_padded(op, fd, prefix);
		write(fd, ": ", 2);
		ft_putnbr_fd(ps->op_count[op], fd);
		write(fd, "\n", 1);
		op++;
	}
}

static void	print_disorder(double disorder, int fd, const char *prefix)
{
	int	percent;
	int	basis_point;
	int	scaled;

	write(fd, prefix, ft_strlen(prefix));
	if (disorder < 0 || disorder > 1)
	{
		write(fd, "err", 3);
		return ;
	}
	scaled = disorder * 10000.0 + 0.5;
	percent = scaled / 100;
	basis_point = scaled % 100;
	write(fd, "disorder: ", 10);
	ft_putnbr_fd(percent, fd);
	write(fd, ".", 1);
	if (basis_point < 10)
		write(fd, "0", 1);
	ft_putnbr_fd(basis_point, fd);
	write(fd, "%", 1);
	write(fd, "\n", 1);
}

static void	print_strategy_and_method(t_ps *ps, int fd, const char *prefix)
{
	t_strategy	strategy;
	t_method	method;

	strategy = ps->strategy;
	method = ps->method;
	write(fd, prefix, ft_strlen(prefix));
	write(fd, "strategy: ", 10);
	if (strategy == ADAPTIVE)
		write(fd, "adaptive", 8);
	else if (strategy == SIMPLE || strategy == MEDIUM || strategy == COMPLEX)
		write(fd, "explicit", 8);
	else
		write(fd, "unknown", 7);
	write(fd, "\n", 1);
	write(fd, prefix, ft_strlen(prefix));
	write(fd, "method: ", 8);
	if (method == SMALL)
		write(fd, "small (n <= 5) / O(1)", 21);
	else if (method == INSERTION)
		write(fd, "simple (insertion) / O(n^2)", 27);
	else if (method == CHUNK)
		write(fd, "medium (chunk) / O(n sqrt n)", 28);
	else if (method == RADIX)
		write(fd, "complex (radix) / O(n log n)", 28);
	write(fd, "\n", 1);
}

void	print_benchmark(t_ps *ps)
{
	int	fd;

	fd = 2;
	print_disorder(ps->disorder, fd, "[bench] ");
	print_strategy_and_method(ps, fd, "[bench] ");
	print_op_counts(ps, fd, "[bench] ");
}

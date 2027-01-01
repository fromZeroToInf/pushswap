/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   benchmark.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stikhomi <stikhomi@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2027/01/01 11:31:15 by stikhomi          #+#    #+#             */
/*   Updated: 2027/01/01 16:14:45 by stikhomi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
The optional benchmark mode (--bench) must display, after sorting:
◦ The computed disorder (% with two decimals).
◦ The name of the strategy used and its theoretical complexity class.
◦ The total number of operations.
◦ The count of each operation type (sa, sb, ss, pa, pb, ra, rb, rr, rra, rrb,
rrr).
The benchmark output must be sent to stderr and only appear when the flag is
present.
*/

#include <unistd.h>

static	void print_op_name_padded(t_op op, int fd, const char *prefix)
{
	write(fd, prefix, ft_strlen(prefix));
	if (op == SA)
		write(fd, " SA", 3);
	else if (op == SB)
		write(fd, " SB", 3);
	else if (op == SS)
		write(fd, " SS", 3);
	else if (op == PA)
		write(fd, " PA", 3);
	else if (op == PB)
		write(fd, " PB", 3);
	else if (op == RA)
		write(fd, " RA", 3);
	else if (op == RB)
		write(fd, " RB", 3);
	else if (op == RR)
		write(fd, " RR", 3);
	else if (op == RRA)
		write(fd, "RRA", 3);
	else if (op == RRB)
		write(fd, "RRB", 3);
	else if (op == RRR)
		write(fd, "RRR", 3);
	else
		write(fd, "ERR", 3);
}

static	void print_op_counts(t_ps *ps, int fd, const char *prefix)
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

static void print_disorder(double disorder, int fd, const char *prefix)
{
	int	percent;
	int	basis_point;
	int	scaled;

	write(fd, prefix, ft_strlen(prefix));
	if (disorder < 0 || disorder > 1)
		write(fd, "err", 3);
	scaled = disorder * 100.0 + 0.5;
	percent = scaled / 100;
	basis_point = scaled % 100;
	write(fd, "disorder: ", 11);
	ft_putnbr_fd(percent, fd);
	write(fd, ".", 1);
	if (basis_point < 10)
		write(fd, "0", 1);
	ft_putnbr_fd(basis_point, fd);
	write(fd, "%", 1);
	write(fd, "\n", 1);
}

static void print_strategy(t_strategy strategy, int fd, const char *prefix)
{
	write(fd, prefix, ft_strlen(prefix));
	write(fd, "strategy: ", 10);
	// FIXME: we don't preserve adaptive??
	if (strategy == ADAPTIVE)
		write(fd, "Adaptive", 8);
	else if (strategy == SIMPLE)
		write(fd, "Simple / O (n ^ 2)", 18);
	else if (strategy == MEDIUM)
		write(fd, "Medium / O(n sqrt n)", 20);
	else if (strategy == COMPLEX)
		write(fd, "Complex / O(n log n)", 20);
	else
		write(fd, "No such strategy!", 17);
	write(fd, "\n", 1);
}

void	print_benchmark(t_ps *ps)
{
	int	fd;
	
	fd = 1;	// FIXME stderr
	print_disorder(ps->disorder, fd, "[bench] ");
	print_strategy(ps->strategy, fd, "[bench] ");
	print_op_counts(ps, fd, "[bench] ");
}
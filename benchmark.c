/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   benchmark.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stikhomi <stikhomi@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2027/01/01 11:31:15 by stikhomi          #+#    #+#             */
/*   Updated: 2027/01/01 14:25:52 by stikhomi         ###   ########.fr       */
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
#include <stdio.h>
// FIXME: print with ft_prinf (no float support?) or write

static	void print_op_counts(t_ps *ps)
{
	int	op;
	int	total;

	op = 0;
	total = 0;
	while (op < OP_COUNT)
	{
		printf("%d: %d\n", op, ps->op_count[op]);
		total += ps->op_count[op];
		op++;
	}
	printf("total count = %d\n", total);
}

void	print_benchmark(t_ps *ps)
{
	if (ps->bench)
		ft_printf("--BENCH--\n"); // FIXME stderr
	printf("disorder = %f\n", ps->disorder);
	printf("strategy = %d\n", ps->strategy);	// FIXME convert to name somehow
	print_op_counts(ps);
}
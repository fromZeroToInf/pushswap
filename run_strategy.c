/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run_strategy.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stikhomi <stikhomi@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2027/01/01 12:26:09 by shur              #+#    #+#             */
/*   Updated: 2027/01/01 14:13:36 by stikhomi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	run_strategy(t_ps *ps)
{
	int	i;

	i = 0;
	ps->disorder = compute_disorder(ps->a);
	if (ps->bench)
	{
		while (i < OP_COUNT)
		{
			ps->op_count[i] = 0;
			i++;
		}
	}
	if (ps->a->size <= 5)
		sort_small(ps);
	else if (ps->strategy == SIMPLE)
		insertion_sort(ps);
	else if (ps->strategy == MEDIUM)
		chunk_sort(ps);
	else if (ps->strategy == COMPLEX)
		radix_sort(ps);
	else
		adaptive_sort(ps);
	if (ps->bench)
		print_benchmark(ps);
}

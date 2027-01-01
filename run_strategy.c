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

static void	choose_method(t_ps *ps)
{
	ps->disorder = compute_disorder(ps->a);
	if (ps->a->size <= 5)
		ps->method = SMALL;
	else if (ps->strategy == SIMPLE)
		ps->method = INSERTION;
	else if (ps->strategy == MEDIUM)
		ps->method = CHUNK;
	else if (ps->strategy == COMPLEX)
		ps->method = RADIX;
	else
	{
		if (ps->disorder < 0.2)
			ps->method = INSERTION;
		else if (ps->disorder < 0.5)
			ps->method = CHUNK;
		else
			ps->method = RADIX;
	}
}

static void	run_chosen_method(t_ps *ps)
{
	if (ps->method == SMALL)
		sort_small(ps);
	else if (ps->method == INSERTION)
		insertion_sort(ps);
	else if (ps->method == CHUNK)
		chunk_sort(ps);
	else if (ps->method == RADIX)
		radix_sort(ps);
}

void	run_strategy(t_ps *ps)
{
	int	i;

	i = 0;
	if (ps->bench)
	{
		while (i < OP_COUNT)
		{
			ps->op_count[i] = 0;
			i++;
		}
	}
	choose_method(ps);
	run_chosen_method(ps);
	if (ps->bench)
		print_benchmark(ps);
}

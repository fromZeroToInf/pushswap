/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stikhomi <stikhomi@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 21:50:25 by shur              #+#    #+#             */
/*   Updated: 2027/01/01 10:57:18 by shur             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <assert.h>

static int	exit_error(t_ps *ps)
{
	stack_free_all(ps);
	write(2, "Error\n", 6);
	return (1);
}

int	main(int argc, char **args)
{
	t_ps	*ps;

	if (argc < 2)
		return (0);
	ps = stack_create_both(argc - 1);
	if (!ps)
		return (exit_error(ps));
	if (!fill_stack(ps->a, argc - 1, args + 1))
		return (exit_error(ps));
	if (stack_is_sorted(ps->a))
	{
		stack_free_all(ps);
		return (0);
	}
	if (!stack_to_ranks(ps->a))
		return (exit_error(ps));
	//insertion_sort(ps);
	//radix_sort(ps);
	//chunk_sort(ps);
	if (ps->a->size <= 5)
		sort_small(ps);
	else
		adaptive_sort(ps);
	assert(stack_is_sorted(ps->a));
	stack_free_all(ps);
	return (0);
}

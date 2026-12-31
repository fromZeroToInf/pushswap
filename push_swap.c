/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stikhomi <stikhomi@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 21:50:25 by shur              #+#    #+#             */
/*   Updated: 2026/12/31 12:03:20 by stikhomi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <assert.h>

int	main(int argc, char **args)
{
	t_ps	*ps;

	if (argc < 2)
		return (1);
	ps = stack_create_both(argc - 1);
	if (!ps)
		return (1);
	if (!fill_stack(ps->a, argc - 1, args + 1))
	{
		stack_free_all(ps);
		return (1);
	}
	if (stack_is_sorted(ps->a))
	{
		stack_free_all(ps);
		return (0);
	}
	stack_to_ranks(ps->a);
	//insertion_sort(ps);
	radix_sort(ps);
	assert(stack_is_sorted(ps->a));
	stack_free_all(ps);
	return (0);
}

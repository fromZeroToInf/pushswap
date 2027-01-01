/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stikhomi <stikhomi@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 21:50:25 by shur              #+#    #+#             */
/*   Updated: 2027/01/01 12:57:00 by shur             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	exit_error(t_ps *ps)
{
	stack_free_all(ps);
	write(2, "Error\n", 6);
	return (1);
}

int	main(int argc, char **args)
{
	t_ps	*ps;
	int		start;

	if (argc < 2)
		return (0);
	ps = stack_create_both(argc - 1);
	if (!ps)
		return (exit_error(ps));
	start = parse_flags_ps(argc, args, ps);
	if (!start)
		return (exit_error(ps));
	if (!fill_stack(ps->a, argc - start, args + start))
		return (exit_error(ps));
	if (stack_is_sorted(ps->a))
	{
		stack_free_all(ps);
		return (0);
	}
	if (!stack_to_ranks(ps->a))
		return (exit_error(ps));
	run_strategy(ps);
	if (!stack_is_sorted(ps->a))
		return (exit_error(ps));
	stack_free_all(ps);
	return (0);
}

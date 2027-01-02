/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_three.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shur <shur@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 15:04:09 by shur              #+#    #+#             */
/*   Updated: 2027/01/02 14:14:55 by shur             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	find_min_pos(t_stack *s)
{
	int	min_val;
	int	min_idx;
	int	i;
	int	cur_val;

	i = 0;
	min_val = INT_MAX;
	min_idx = 0;
	while (i < s->size)
	{
		cur_val = s->arr[stack_get_pos(s, i)];
		if (cur_val < min_val)
		{
			min_val = cur_val;
			min_idx = i;
		}
		i++;
	}
	return (min_idx);
}

static void	push_min(t_ps *ps)
{
	int	min_pos;
	int	times;

	min_pos = find_min_pos(ps->a);
	if (min_pos <= ps->a->size / 2)
	{
		while (min_pos)
		{
			ra(ps);
			min_pos--;
		}
	}
	else
	{
		times = ps->a->size - min_pos;
		while (times)
		{
			rra(ps);
			times--;
		}
	}
	pb(ps);
}

static void	sort_three(t_ps *ps)
{
	int	max_pos;

	max_pos = find_max_pos(ps->a);
	if (max_pos == 1)
		rra(ps);
	else if (max_pos == 0)
		ra(ps);
	if (!stack_is_sorted(ps->a))
		sa(ps);
}

void	sort_small(t_ps *ps)
{
	while (ps->a->size > 3)
	{
		push_min(ps);
	}
	sort_three(ps);
	while (ps->b->size)
		pa(ps);
}

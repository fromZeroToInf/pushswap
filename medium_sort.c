/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shur <shur@42berlin.de>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 11:43:38 by shur              #+#    #+#             */
/*   Updated: 2026/12/31 14:46:43 by shur             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	int_sqrt(int n)
{
	int	i;

	i = 1;
	while (i <= n)
	{
		if (i * i <= n)
			i++;
		else
			break ;
	}
	return (i - 1);
}

static void	push_chunk(t_ps *ps, int limit)
{
	t_stack	*a;
	int		i;
	int		count;

	i = 0;
	a = ps->a;
	count = a->size;
	while (i < count)
	{
		if (a->arr[stack_get_pos(a, 0)] < limit)
			pb(ps);
		else
			ra(ps);
		i++;
	}
}

static int	find_max_pos(t_stack *s)
{
	int	max_idx;
	int	max_val;
	int	i;
	int	cur_val;

	max_idx = 0;
	max_val = INT_MIN;
	i = 0;
	while (i < s->size)
	{
		cur_val = s->arr[stack_get_pos(s, i)];
		if (cur_val > max_val)
		{
			max_val = s->arr[stack_get_pos(s, i)];
			max_idx = i;
		}
		i++;
	}
	return (max_idx);
}

static void	pull_max(t_ps *ps)
{
	int	max_pos;
	int	times;

	max_pos = find_max_pos(ps->b);
	if (max_pos <= ps->b->size / 2)
	{
		while (max_pos)
		{
			rb(ps);
			max_pos--;
		}
	}
	else
	{
		times = ps->b->size - max_pos;
		while (times)
		{
			rrb(ps);
			times--;
		}
	}
	pa(ps);
}

void	chunk_sort(t_ps *ps)
{
	int	chunk_size;
	int	limit;

	chunk_size = int_sqrt(ps->a->size);
	limit = chunk_size;
	while (ps->a->size)
	{
		push_chunk(ps, limit);
		limit += chunk_size;
	}
	while (ps->b->size)
		pull_max(ps);
}

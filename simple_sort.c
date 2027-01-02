/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shur <shur@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 06:15:15 by shur              #+#    #+#             */
/*   Updated: 2027/01/02 14:14:41 by shur             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	rotate_back(t_ps *ps, int *rot_cnt)
{
	while (*rot_cnt)
	{
		rrb(ps);
		(*rot_cnt)--;
	}
}

static void	insert_between(t_ps *ps, int *rot_cnt)
{
	int	*a_arr;
	int	*b_arr;

	a_arr = ps->a->arr;
	b_arr = ps->b->arr;
	while (*rot_cnt < ps->b->size)
	{
		if (a_arr[ps->a->head] < b_arr[ps->b->head])
			rb(ps);
		else
			break ;
		(*rot_cnt)++;
	}
	pb(ps);
	rotate_back(ps, rot_cnt);
}

void	insertion_sort(t_ps *ps)
{
	t_stack	*a;
	t_stack	*b;
	int		rot_cnt;

	a = ps->a;
	b = ps->b;
	rot_cnt = 0;
	pb(ps);
	while (a->size > 0)
		insert_between(ps, &rot_cnt);
	while (b->size > 0)
		pa(ps);
}

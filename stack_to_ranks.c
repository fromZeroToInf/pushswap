/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_to_ranks.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shur <shur@42berlin.de>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/29 20:04:47 by shur              #+#    #+#             */
/*   Updated: 2026/12/29 20:48:04 by shur             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_rank(t_stack *s, int num)
{
	int	rank;
	int	i;

	rank = 0;
	i = 0;
	while (i < s->size)
	{
		if (s->arr[stack_get_pos(s, i)] < num)
			rank += 1;
		i++;
	}
	return (rank);
}

int	stack_to_ranks(t_stack *s)
{
	int	*ranks;
	int	i;

	ranks = malloc(sizeof(int) * s->size);
	if (!ranks)
		return (0);
	i = 0;
	while (i < s->size)
	{
		ranks[i] = get_rank(s, s->arr[stack_get_pos(s, i)]);
		i++;
	}
	i = 0;
	while (i < s->size)
	{
		s->arr[stack_get_pos(s, i)] = ranks[i];
		i++;
	}
	free(ranks);
	return (1);
}

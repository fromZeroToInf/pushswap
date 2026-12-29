/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shur <shur@42berlin.de>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 07:48:04 by shur              #+#    #+#             */
/*   Updated: 2026/12/28 08:00:51 by shur             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

double	compute_disorder(t_stack *a)
{
	int	mistakes;
	int	total_pairs;
	int	i;
	int	j;

	if (a->size < 2)
		return (0.0);
	mistakes = 0;
	total_pairs = 0;
	i = 0;
	j = 0;
	while (i < a->size)
	{
		j = i + 1;
		while (j < a->size)
		{
			total_pairs += 1;
			if (a->arr[stack_get_pos(a, i)] > a->arr[stack_get_pos(a, j)])
				mistakes += 1;
			j++;
		}
		i++;
	}
	return ((double)mistakes / (double)total_pairs);
}

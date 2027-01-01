/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run_strategy.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shur <shur@42berlin.de>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2027/01/01 12:26:09 by shur              #+#    #+#             */
/*   Updated: 2027/01/01 12:56:01 by shur             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	run_strategy(t_ps *ps)
{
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
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_reverse_rotate.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shur <shur@42berlin.de>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 16:07:26 by shur              #+#    #+#             */
/*   Updated: 2026/12/25 16:09:57 by shur             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	rra(t_ps *ps)
{
	reverse_rotate(ps->a);
	write(1, "rra\n", 4);
}

void	rrb(t_ps *ps)
{
	reverse_rotate(ps->b);
	write(1, "rrb\n", 4);
}

void	rrr(t_ps *ps)
{
	reverse_rotate(ps->a);
	reverse_rotate(ps->b);
	write(1, "rrr\n", 4);
}

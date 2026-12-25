/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_rotate.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shur <shur@42berlin.de>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 16:04:07 by shur              #+#    #+#             */
/*   Updated: 2026/12/25 16:07:09 by shur             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ra(t_ps *ps)
{
	rotate(ps->a);
	write(1, "ra\n", 3);
}

void	rb(t_ps *ps)
{
	rotate(ps->b);
	write(1, "rb\n", 3);
}

void	rr(t_ps *ps)
{
	rotate(ps->a);
	rotate(ps->b);
	write(1, "rr\n", 3);
}

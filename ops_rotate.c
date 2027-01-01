/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_rotate.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stikhomi <stikhomi@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 16:04:07 by shur              #+#    #+#             */
/*   Updated: 2027/01/01 14:27:29 by stikhomi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ra(t_ps *ps)
{
	rotate(ps->a);
	write(1, "ra\n", 3);
	ps->op_count[RA]++;
}

void	rb(t_ps *ps)
{
	rotate(ps->b);
	write(1, "rb\n", 3);
	ps->op_count[RB]++;
}

void	rr(t_ps *ps)
{
	rotate(ps->a);
	rotate(ps->b);
	write(1, "rr\n", 3);
	ps->op_count[RR]++;
}

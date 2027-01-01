/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_push.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stikhomi <stikhomi@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 15:59:46 by shur              #+#    #+#             */
/*   Updated: 2027/01/01 14:26:49 by stikhomi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	pa(t_ps *ps)
{
	push(ps->a, ps->b);
	write(1, "pa\n", 3);
	ps->op_count[PA]++;
}

void	pb(t_ps *ps)
{
	push(ps->b, ps->a);
	write(1, "pb\n", 3);
	ps->op_count[PB]++;
}

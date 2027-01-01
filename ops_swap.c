/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_swap.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stikhomi <stikhomi@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 15:35:59 by shur              #+#    #+#             */
/*   Updated: 2027/01/01 14:27:41 by stikhomi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sa(t_ps *ps)
{
	swap(ps->a);
	write(1, "sa\n", 3);
	ps->op_count[SA]++;
}

void	sb(t_ps *ps)
{
	swap(ps->b);
	write(1, "sb\n", 3);
	ps->op_count[SB]++;
}

void	ss(t_ps *ps)
{
	swap(ps->a);
	swap(ps->b);
	write(1, "ss\n", 3);
	ps->op_count[SS]++;
}
